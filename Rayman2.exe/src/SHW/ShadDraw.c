#include "GAM.h"
#include "MMG/Specif/PC_DscFile.h"
#include "SCT/Specif/PC_Sector.h"
#include "SHW/ShwFunct.h"
#include "GLI/Material.h"
#include "GEO/color.h"
#include "GEO/Culling.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "GEO/GeoObj.h"
#include "GEO/Element.h"

#include "GLI/GLD.h"
#include "SHW/ShwConst.h"

/* 0x005115CC */
GLD_tdstDeviceAttributes    g_stDevAttrib;
ACP_tdxHandleOfMaterial     g_hShadowPolygonVisualMaterial;
GMT_tdxHandleToGameMaterial g_hShadowPolygonGameMaterial;
GMT_tdxHandleToGameMaterial g_hShadowPolygonGameMaterialInit;
short                       g_xIndexOfShadow;

ACP_tdxHandleOfObject       p_hHandleOfGeometricShadowObject[SHW_C_xNbMaxOfShadows];
ACP_tdxHandleOfElement      g_p_hHandleOfElementForShadow[SHW_C_xNbMaxOfShadows];

/* 0x005116A4 */
GLI_tdstTexture             *g_p_stTextureOfTextureShadow;

/* 0x0044C310 */
void SHW_fn_vInitShadow(GLD_tdhDevice _hGLDDevice)
{
	ACP_tdxIndex                 xNbMaxOfPoints=SHW_C_xNbMaxOfPointsPerShadow;
	ACP_tdxIndex                 xNbMaxOfFaces=SHW_C_xNbMaxOfFacesPerShadow;
	ACP_tdxIndex                 i;
	ACP_tdxHandleOfObject		 *p_hHandleGeoShwObj;
	ACP_tdxHandleOfElement		 *p_hHandleOfElementForShadow;
	GEO_tdstColor                stColor;

	if (SNA_fn_ucGetLoadType() != 1)
	{
		GLI_xCreateMaterial(&g_hShadowPolygonVisualMaterial);
		stColor.xR = 0.0f;
		stColor.xG = 0.0f;
		stColor.xB = 0.0f;
		stColor.xA = 0.0f;
		GLI_xSetMaterialAmbientCoef(g_hShadowPolygonVisualMaterial, &stColor);
		GLI_xSetMaterialDiffuseCoef(g_hShadowPolygonVisualMaterial, &stColor);
		GLI_xSetMaterialSpecularCoef(g_hShadowPolygonVisualMaterial, 2, &stColor);
		/* 0x00426F40 */
		GLI_xSetMaterialType(g_hShadowPolygonVisualMaterial, 0xFFFFFFFF);
	}

	GLD_bGetDeviceAttributes(_hGLDDevice,&g_stDevAttrib);

	if (SNA_fn_ucGetLoadType() != 1)
	{
		GLI_xSetMaterialTexture(g_hShadowPolygonVisualMaterial, g_p_stTextureOfTextureShadow);
		g_hShadowPolygonGameMaterial = GMT_fn_hCreateGameMaterial();
		GMT_fn_vSetVisualMaterial(g_hShadowPolygonGameMaterial, g_hShadowPolygonVisualMaterial);

		p_hHandleGeoShwObj = p_hHandleOfGeometricShadowObject;
		p_hHandleOfElementForShadow = g_p_hHandleOfElementForShadow;

		for (i=0;i<SHW_C_xNbMaxOfShadows;i++, p_hHandleGeoShwObj++,	p_hHandleOfElementForShadow++)
		{
			GEO_vCreateGeometricObject(p_hHandleGeoShwObj,xNbMaxOfPoints,1);
			GEO_vCreateElementIndexedTriangles(*p_hHandleGeoShwObj,p_hHandleOfElementForShadow,xNbMaxOfFaces,xNbMaxOfPoints);
			GEO_vSetGameMaterialOfIndexedTriangles(*p_hHandleGeoShwObj,*p_hHandleOfElementForShadow,g_hShadowPolygonGameMaterial);
		}
	}

	g_hShadowPolygonGameMaterialInit = g_hShadowPolygonGameMaterial;
}

#include "SCT/Sector.h"
#include "SCT/SectExt.h"
#include "GLI/watrplan.h"
#include "POS.h"
#include "MTH/MTH3D.h"
#include "HIE/HieSpObj.h"
#include "GAM/Actions/StdGame.h"
#include "GLI/Object.h"
#include "GLI/GLI_Defn.h"
#include "GAM/PlayAnim.h"
#include "SPO/HieExt.h"
#include "COL/Inters.h"

#define SHW_C_xMinZValueForShadowedFace  MTH_M_xConstFloatToReal(0.5f)

#include "AI.h"

/* 0x0044C440 */
void SHW_fn_vInitShadowCounter(void)
{
	g_xIndexOfShadow=0;
}

/* 0x0044C450 */
void __cdecl SHW_fn_vSentToViewPort(struct GLD_tdstViewportAttributes_ *_p_stVpt,
                                                    HIE_tdxHandleToSuperObject _hHandleOfCharacter,
                                                    HIE_tdxHandleToSuperObject _hSprObjSector,
                                                    long _lSectorDrawmask,
                                                    ACP_tdxHandleOfObject _hHandleOfGeometricShadowObject)
{
	register long							lAdditionnalDrawMask = 0;
	register ACP_tdxBool					bTransparenceSetting = FALSE;
	register MTH_tdxReal					fGlobalAlphaTemp;
    MTH_tdxReal xTransparence;

    g_hShadowPolygonGameMaterial = fn_x3dDataGetShadowMaterialFromSO(_hHandleOfCharacter);
    GEO_vSetGameMaterialOfIndexedTriangles(_hHandleOfGeometricShadowObject, g_p_hHandleOfElementForShadow[g_xIndexOfShadow], g_hShadowPolygonGameMaterial);
    HIE_fn_bLoadIdentity();

    if (fn_ulStandardGameGetCustomBitsSO(_hHandleOfCharacter) & GAM_C_CustBitUsesTransparencyZone) {
        fGlobalAlphaTemp = GLI_vGetGlobalAlpha();
        xTransparence = HIE_fn_fGetSuperObjectTransparenceLevel(_hHandleOfCharacter);
        GLI_vSetGlobalAlpha(GEO_xGetZFarTransparencyLevel() * xTransparence);
        _lSectorDrawmask &= ~(GLI_C_lNotForceZSorting | GLI_C_lIsNotGrided);
        bTransparenceSetting = TRUE;
    } else if ((HIE_fn_lGetSuperObjectDrawMask(_hHandleOfCharacter) & GLI_C_lIsNotGrided) == 0) {
        _lSectorDrawmask &= ~(GLI_C_lNotForceZSorting | GLI_C_lIsNotGrided);
        fGlobalAlphaTemp = GLI_vGetGlobalAlpha();
        xTransparence = HIE_fn_fGetSuperObjectTransparenceLevel(_hHandleOfCharacter);
        GLI_vSetGlobalAlpha(xTransparence);
        bTransparenceSetting = TRUE;
    } else {
        lAdditionnalDrawMask = - GLI_C_lNotForceZSorting - GLI_C_lIsWriteZBuffer;
    }

    GLI_xSendObjectToViewportWithLights(_p_stVpt, _hHandleOfGeometricShadowObject, lAdditionnalDrawMask | _lSectorDrawmask);

	if (bTransparenceSetting)
		GLI_vSetGlobalAlpha(fGlobalAlphaTemp);
    HIE_fn_vPopMatrix();
}

/* 0x0044C540 */
MTH_tdxReal SHW_fn_vComputeZofShadowPoint (MTH3D_tdstVector	*_p_stPickedPoint,
										   MTH3D_tdstVector	*_p_stGlobalNormalOfPickedFace,
										   MTH_tdxReal		_xInvGlobalNormalxZ,
										   MTH_tdxReal		_xOffsetX,
										   MTH_tdxReal		_xOffsetY)
{
	return (MTH_M_xSub (_p_stPickedPoint->xZ,
		MTH_M_xMul(_xInvGlobalNormalxZ,
			   MTH_M_xAdd(
				  MTH_M_xMul(_p_stGlobalNormalOfPickedFace->xX, MTH_M_xSub(_xOffsetX, _p_stPickedPoint->xX)),
				  MTH_M_xMul(_p_stGlobalNormalOfPickedFace->xY, MTH_M_xSub(_xOffsetY, _p_stPickedPoint->xY))
											 )
								  )
						)
		   );
}

extern unsigned long g_ulSpoMask;

/* 0x0044C570 */
void SHW_fn_vDrawShadow( struct GLD_tdstViewportAttributes_ *p_stVpt,
            HIE_tdxHandleToSuperObject hHandleOfCharacter,
            HIE_tdxHandleToSuperObject _hSprObjSector,
            long SectorDrawmask
            )
{
    HIE_tdstSuperObject *p_ucSO;
    HIE_tdstSuperObject *p_ucSectorSO;
    ACP_tdxHandleOfObject p_ucElem;
    HIE_tdstSuperObject *p_ucFather;
    HIE_tdstSuperObject *p_ucCand;
    HIE_tdstSuperObject *hHitSO;
    POS_tdstCompletePosition *p_stMatrix;
    unsigned long       ulCustomBits;
    float               xSizeA;
    float               xSizeB;
    float               xSizeB2;
    float               xInvZ;
    float               xLen;
    float               xInvLen;
    float               xScale;
    float               xAxisX;
    float               xAxisY;
    float               xDepthX;
    float               xDepthY;
    ACP_tdst2DUVValues  stUV;
    int                 bHit;
    int                 iCount;
    long                i;
    long                j;
    SECT_tdxHandleOfElementLstCharacter               hCharacterList;
    SECT_tdxHandleOfElementLstCollisionInteraction    hCollisionElement;
    SECT_tdxHandleOfElementLstActivityInteraction     hInteractionElement;
    MTH3D_tdstVector    stOrigin;
    MTH3D_tdstVector    stEnd;
    MTH3D_tdstVector    stBoxMin;
    MTH3D_tdstVector    stBoxMax;
    MTH3D_tdstVector    stHit;
    MTH3D_tdstVector    stNormal;
    MTH3D_tdstVector    stVertex;
    MTH3D_tdstVector    stDouble;

    p_ucSO       = hHandleOfCharacter;
    p_ucSectorSO = _hSprObjSector;

    if (fn_x3dDataGetShadowMaterialFromSO(p_ucSO) != 0
        && HIE_fn_SO_bIsSuperimposed(p_ucSO) == 0
        && fn_bf1StandardGameGetIsActive(M_GetMSHandle(p_ucSO, StandardGame)) != 0
        && ((((ulCustomBits = fn_ulStandardGameGetCustomBitsSO(hHandleOfCharacter)) & GAM_C_CustBitUsesTransparencyZone) == 0)
            || GEO_xGetZFarTransparencyLevel() != 0.0f)
        && fn_x3dDataGetShadowQualityFromSO(p_ucSO) != 0
        && g_xIndexOfShadow < SHW_C_xNbMaxOfShadows)
    {
        p_stMatrix   = HIE_fn_hGetSuperObjectGlobalMatrix(p_ucSO);
        bHit         = 0;
        hHitSO       = 0;
        POS_fn_vGetTranslationVector(p_stMatrix, &stOrigin);
        p_ucElem = p_hHandleOfGeometricShadowObject[g_xIndexOfShadow];

        g_ulSpoMask = 0;
        stOrigin.xZ = stOrigin.xZ + 1.8f;
        p_ucFather = HIE_fn_hGetSuperObjectFather(p_ucSO);
        xSizeA = MTH_M_xAbs(fn_x3dDataGetShadowScaleXFromSO(p_ucSO));
        xSizeB = MTH_M_xAbs(fn_x3dDataGetShadowScaleYFromSO(p_ucSO));
        stEnd.xX = 0.0f;
        stEnd.xY = 0.0f;
        stEnd.xZ = -14.5f;

        if ((HIE_fn_ulGetSuperObjectType(p_ucFather) & HIE_C_ulActor) == 0) {

            SECT_M_ForEachCharListInSector(p_ucSectorSO, hCharacterList, i)
            {
                p_ucCand = SECT_GetCharacterInList(hCharacterList);
                if (p_ucCand != p_ucSO
                    && (fn_ulStandardGameGetCustomBitsSO(p_ucCand) & GAM_C_CustBitShadowOnMe) != 0
                    && fn_bf1StandardGameGetIsActive(M_GetMSHandle(p_ucCand, StandardGame))
                    && HIE_bIntersectSegmentWithFirstSuperObject(&stOrigin, &stEnd,
                           p_ucCand, &stHit, &stNormal,
                           &hHitSO) != 0)
                {
                    bHit |= MTH_M_bGreater(stNormal.xZ, SHW_C_xMinZValueForShadowedFace);
                }
            }

            g_ulSpoMask = HIE_C_Flag_ulNoShadowOnMe;
            if (HIE_bIntersectSegmentWithFirstSuperObject(&stOrigin, &stEnd,
                    p_ucSectorSO, &stHit, &stNormal,
                    &hHitSO) != 0)
            {
                bHit |= MTH_M_bGreater(stNormal.xZ, SHW_C_xMinZValueForShadowedFace);
            }
            g_ulSpoMask = 0;

            SECT_M_ForEachActivityNodeInActivityInteractionList(p_ucSectorSO, hInteractionElement, i)
            {
                HIE_tdstSuperObject         *hSector;
                SECT_tdxHandleOfSectorObject hSectorObject;

                hSector = SECT_GetSectorInActivityList(hInteractionElement);
                hSectorObject = (SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(hSector);
                SECT_fn_vGetMinPointInBorder(hSectorObject, &stBoxMin);
                SECT_fn_vGetMaxPointInBorder(hSectorObject, &stBoxMax);
                if (INT_fn_bDetectIntersectSegmentWithBox(&stOrigin, &stEnd, &stBoxMin,
                                                          &stBoxMax, 0) != 0)
                {
                    SECT_M_ForEachCharListInSector(hSector, hCharacterList, j)
                    {
                        p_ucCand = SECT_GetCharacterInList(hCharacterList);
                        if ((fn_ulStandardGameGetCustomBitsSO(p_ucCand) & GAM_C_CustBitShadowOnMe) != 0
                            && fn_bf1StandardGameGetIsActive(M_GetMSHandle(p_ucCand, StandardGame))
                            && HIE_bIntersectSegmentWithFirstSuperObject(&stOrigin, &stEnd,
                                   p_ucCand, &stHit, &stNormal,
                                   &hHitSO) != 0)
                        {
                            bHit |= MTH_M_bGreater(stNormal.xZ, SHW_C_xMinZValueForShadowedFace);
                        }
                    }
                }
            }

            g_ulSpoMask = HIE_C_Flag_ulNoShadowOnMe;
            SECT_M_ForEachCollisionNodeInCollisionInteractionList(p_ucSectorSO, hCollisionElement, i)
            {
                if (HIE_bIntersectSegmentWithFirstSuperObject(&stOrigin, &stEnd,
                        SECT_GetSectorInCollisionList(hCollisionElement), &stHit, &stNormal,
                        &hHitSO) != 0)
                {
                    bHit |= MTH_M_bGreater(stNormal.xZ, SHW_C_xMinZValueForShadowedFace);
                }
            }
        }
        else {

            if ((fn_ulStandardGameGetCustomBitsSO(p_ucFather) & GAM_C_CustBitShadowOnMe) != 0
                && fn_bf1StandardGameGetIsActive(M_GetMSHandle(p_ucFather, StandardGame)) != 0
                && HIE_bIntersectSegmentWithFirstSuperObject(&stOrigin, &stEnd,
                       p_ucFather, &stHit, &stNormal,
                       &hHitSO) != 0)
            {
                if (stNormal.xZ <= SHW_C_xMinZValueForShadowedFace) {
                    bHit = 0;
                }
                else {
                    bHit = 1;
                }
            }
        }

        if (bHit && MTH_M_bGreater(stNormal.xZ, SHW_C_xMinZValueForShadowedFace)) {
            xInvZ = 1.0f / stNormal.xZ;
            POS_fn_vGetRotationMatrix(p_stMatrix, &stBoxMin, &stVertex, &stVertex);
            if (MTH_M_xAbs(stBoxMin.xX) < 0.1f && MTH_M_xAbs(stBoxMin.xY) < 0.1f) {
                stBoxMin.xX = 0.70710677f;
                stBoxMin.xY = 0.70710677f;
            }
            xLen = MTH_M_xSqrt(stBoxMin.xY * stBoxMin.xY + stBoxMin.xX * stBoxMin.xX);
            stBoxMin.xZ = 0.0f;
            xInvLen = 1.0f / xLen;
            xScale = 1.0f / ((stOrigin.xZ - stHit.xZ) * 0.3f - -1.0f);
            stBoxMin.xX = stBoxMin.xX * xInvLen;
            stBoxMin.xY = stBoxMin.xY * xInvLen;
            xSizeA = xSizeA * xScale;
            xSizeB2 = xSizeB * xScale;
            xAxisX = stBoxMin.xX * xSizeA;
            xAxisY = stBoxMin.xY * xSizeA;
            xDepthX = stBoxMin.xX * xSizeB2;
            xDepthY = stBoxMin.xY * xSizeB2;

            if (((((g_cSinusEffectState == 1)
                   && (HIE_fn_lGetSuperObjectDrawMask(hHitSO) & GLI_C_lHasNotSinusEffect) == 0)
                  || (g_cSinusEffectState == 2
                      && (HIE_fn_lGetSuperObjectDrawMask(hHitSO) & GLI_C_lHasNotSinusEffect) != 0))
                 || g_cSinusEffectState == 3)
                && (stHit.xZ = stHit.xZ + SCT_PC_g_xMirrorHeightOffset,
                    stOrigin.xZ - stHit.xZ < 0.3))
            {
                stHit.xZ = stOrigin.xZ - 0.3f;
            }

            stVertex.xX = stHit.xX + (xAxisX - xDepthY);
            stVertex.xY = (stHit.xY + xAxisY) + xDepthX;
            stHit.xZ = stHit.xZ - -0.03f;
            stVertex.xZ = SHW_fn_vComputeZofShadowPoint(&stHit, &stNormal, xInvZ,
                                                      stVertex.xX, stVertex.xY);

            GEO_vSetPointOfObject(p_ucElem, &stVertex, 0);
            stUV.xU = 0.0f;
            stUV.xV = 0.0f;
            GEO_vSetUVOfIndexedTriangles(p_ucElem, 0, 0, &stUV);

            stDouble.xX = stHit.xX + stHit.xX;
            stDouble.xY = stHit.xY + stHit.xY;
            stDouble.xZ = stHit.xZ + stHit.xZ;
            stVertex.xX = stDouble.xX - stVertex.xX;
            stVertex.xY = stDouble.xY - stVertex.xY;
            stVertex.xZ = stDouble.xZ - stVertex.xZ;
            GEO_vSetPointOfObject(p_ucElem, &stVertex, 2);
            stUV.xU = 1.0f;
            stUV.xV = 1.0f;
            GEO_vSetUVOfIndexedTriangles(p_ucElem, 0, 2, &stUV);

            stVertex.xX = (stHit.xX + xAxisX) + xDepthY;
            stVertex.xY = stHit.xY + (xAxisY - xDepthX);
            stVertex.xZ = SHW_fn_vComputeZofShadowPoint(&stHit, &stNormal, xInvZ,
                                                      stVertex.xX, stVertex.xY);
            GEO_vSetPointOfObject(p_ucElem, &stVertex, 1);
            stUV.xU = 1.0f;
            stUV.xV = 0.0f;
            GEO_vSetUVOfIndexedTriangles(p_ucElem, 0, 1, &stUV);

            stVertex.xX = stDouble.xX - stVertex.xX;
            stVertex.xY = stDouble.xY - stVertex.xY;
            stVertex.xZ = stDouble.xZ - stVertex.xZ;
            GEO_vSetPointOfObject(p_ucElem, &stVertex, 3);
            stUV.xU = 0.0f;
            stUV.xV = 1.0f;
            GEO_vSetUVOfIndexedTriangles(p_ucElem, 0, 3, &stUV);

            GEO_vSetFaceOfIndexedTriangles(p_ucElem, 0, 0, 0, 3, 1);
            GEO_vSetIndexedUVOfFaceOfIndexedTriangles(p_ucElem, 0, 0, 0, 3, 1);
            GEO_vSetFaceOfIndexedTriangles(p_ucElem, 0, 1, 1, 3, 2);
            GEO_vSetIndexedUVOfFaceOfIndexedTriangles(p_ucElem, 0, 1, 1, 3, 2);

            p_ucElem->xNbPoints = 4;
            ((GEO_tdstElementIndexedTriangles *)p_ucElem->d_stListOfElements[0])->xNbFaces = 2;
            SHW_fn_vSentToViewPort(p_stVpt, hHandleOfCharacter,
                                                   _hSprObjSector, SectorDrawmask,
                                                   p_ucElem);
            g_xIndexOfShadow++;
        }
    }
}
