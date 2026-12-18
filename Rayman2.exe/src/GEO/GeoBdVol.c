#include "GEO/GEO_types.h"
#include "GEO/GeoObj.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "POS/POS_types.h"
#include "HIE/HIE_types.h"
#include "MMG/MMG_alloc.h"
#include "GEO/GeoMem.h"
#include "GEO/GEO_globals.h"
#include "GLD/GLD_Pub.h"
#include "GEO/Culling.h"
#include "GEO/GeoBdVol.h"
#include "GLI/Vpt3D.h"
#include "POS/PosProto.h"
#include "HDL/HDL.h"
#include "GEO/GeoSprit.h"
/* 0x004A71A4 */
GMT_tdxHandleToGameMaterial gs_hMaterial = NULL;

/* 0x0041B4E0 */
void __cdecl GEO_fn_vInitBoundingVolumeMaterial(void)
{
    gs_hMaterial = GMT_fn_hCreateGameMaterial();
}

/* 0x0041B4F0 */
void __cdecl GEO_fn_vAddObjectToBox(GEO_tdstGeometricObject *p_stObj, POS_tdstCompletePosition *p_stMatrix,
                                                     MTH3D_tdstVector *p_stMax, MTH3D_tdstVector *p_stMin)
{
    float  *pfPoint;
    float  *pfM;
    float  *pfSpriteSize;
    GEO_tdstElementSprite *piSpriteSet;
    float  *pfSpritePt;
    float   fX, fY;
    float   fRadius;
    float   fScale;
    MTH3D_tdstVector stPt;
    MTH3D_tdstVector stSp;
    int     iPoint;
    int     iElem;
    int     iOffset;
    int     iSprite;

    pfPoint = (float *)p_stObj->d_stListOfPoints;
    iPoint = 0;
    if (0 < (short)p_stObj->xNbPoints) {
        pfM = (float *)&p_stMatrix->stTransformMatrixPriv;
        do {
            MTH3D_M_vMulMatrixVector(&stPt, (MTH3D_tdstMatrix *)pfM, (MTH3D_tdstVector *)pfPoint);
            if (stPt.xX < p_stMin->xX) {
                p_stMin->xX = stPt.xX;
            }
            if (stPt.xX > p_stMax->xX) {
                p_stMax->xX = stPt.xX;
            }
            if (p_stMin->xY > stPt.xY) {
                p_stMin->xY = stPt.xY;
            }
            if (p_stMax->xY < stPt.xY) {
                p_stMax->xY = stPt.xY;
            }
            if (p_stMin->xZ > stPt.xZ) {
                p_stMin->xZ = stPt.xZ;
            }
            if (p_stMax->xZ < stPt.xZ) {
                p_stMax->xZ = stPt.xZ;
            }
            iPoint = iPoint + 1;
            pfPoint = pfPoint + 3;
        } while (iPoint < (short)p_stObj->xNbPoints);
    }

    iElem = 0;
    if (0 < p_stObj->xNbElements) {
        do {
            if (p_stObj->d_xListOfElementsTypes[iElem] == GEO_C_xElementSprites) {
                piSpriteSet = (GEO_tdstElementSprite *)p_stObj->d_stListOfElements[iElem];
                iSprite = 0;
                if (0 < piSpriteSet->xNbSprites) {
                    pfM = (float *)&p_stMatrix->stTransformMatrixPriv;
                    iOffset = 0;
                    do {
                        pfSpriteSize = &((GEO_tdstIndexedSprite *)((char *)piSpriteSet->d_stListOfSprites + iOffset))->hSprite->d_xSizeOfSprite->xX;
                        fX = pfSpriteSize[0];
                        fY = pfSpriteSize[1];
                        fScale = POS_fn_xGetMaxScale(p_stMatrix);
                        pfSpritePt = (float *)(p_stObj->d_stListOfPoints +
                                               ((GEO_tdstIndexedSprite *)((char *)piSpriteSet->d_stListOfSprites + iOffset))->xCenterPoint);
                        fRadius = MTH_M_xSqrt(fY * fY + fX * fX) * 0.5f * fScale;
                        {
                            float  tX;
                            float  tY;
                            float  tZ;
                            float  lo;
                            float  hi;
                            MTH3D_M_vMulMatrixVector(&stSp, (MTH3D_tdstMatrix *)pfM, (MTH3D_tdstVector *)pfSpritePt);
                            tX = stSp.xX;
                            tY = stSp.xY;
                            tZ = stSp.xZ;
                            lo = tX - fRadius;
                            if (p_stMin->xX < lo) {
                                lo = p_stMin->xX;
                            }
                            p_stMin->xX = lo;
                            lo = tY - fRadius;
                            if (p_stMin->xY < lo) {
                                lo = p_stMin->xY;
                            }
                            p_stMin->xY = lo;
                            lo = tZ - fRadius;
                            if (p_stMin->xZ < lo) {
                                lo = p_stMin->xZ;
                            }
                            p_stMin->xZ = lo;
                            hi = tX + fRadius;
                            if (hi < p_stMax->xX) {
                                hi = p_stMax->xX;
                            }
                            p_stMax->xX = hi;
                            hi = tY + fRadius;
                            if (hi < p_stMax->xY) {
                                hi = p_stMax->xY;
                            }
                            p_stMax->xY = hi;
                            hi = tZ + fRadius;
                            if (hi < p_stMax->xZ) {
                                hi = p_stMax->xZ;
                            }
                            p_stMax->xZ = hi;
                        }
                        iOffset = iOffset + sizeof(GEO_tdstIndexedSprite);
                        iSprite = iSprite + 1;
                    } while (iSprite < piSpriteSet->xNbSprites);
                }
            }
            iElem = iElem + 1;
        } while (iElem < p_stObj->xNbElements);
    }
}

/* 0x0041b7c0 */
void GEO_xMergeSpheres(
    MTH3D_tdstVector *p_stOutCenter, MTH_tdxReal *p_xOutRadius,
    MTH3D_tdstVector *p_stCenterA,   MTH_tdxReal  xRadiusA,
    MTH3D_tdstVector *p_stCenterB,   MTH_tdxReal  xRadiusB)
{
    MTH3D_tdstVector stDiff;
    MTH_tdxReal xDist, xT;

    MTH3D_M_vSubVector(&stDiff, p_stCenterA, p_stCenterB);
    xDist = MTH_M_xSqrt(MTH3D_M_xDotProductVector(&stDiff, &stDiff));

    if (xDist + xRadiusA <= xRadiusB) {
        MTH3D_M_vCopyVector(p_stOutCenter, p_stCenterB);
        *p_xOutRadius = xRadiusB;
        return;
    }
    if (xDist + xRadiusB < xRadiusA) {
        MTH3D_M_vCopyVector(p_stOutCenter, p_stCenterA);
        *p_xOutRadius = xRadiusA;
        return;
    }

    xT = (1.0f - (xRadiusA - xRadiusB) / xDist) * 0.5f;
    MTH3D_M_vLinearInterpolVector(p_stOutCenter, p_stCenterA, p_stCenterB, xT);
    *p_xOutRadius = (xRadiusA + xDist + xRadiusB) * 0.5f;
}

/* 0x0041b8f0 */
void GEO_xGrowSphereWithPoint(
    MTH3D_tdstVector *p_stOutCenter, MTH_tdxReal *p_xOutRadius,
    MTH3D_tdstVector *p_stInCenter,  MTH_tdxReal  xInRadius,
    MTH3D_tdstVector *p_stPoint)
{
    MTH3D_tdstVector stDiff;
    MTH_tdxReal xDist, xT;

    MTH3D_M_vSubVector(&stDiff, p_stInCenter, p_stPoint);
    xDist = MTH_M_xSqrt(MTH3D_M_xDotProductVector(&stDiff, &stDiff));

    if (xDist <= xInRadius) {
        MTH3D_M_vCopyVector(p_stOutCenter, p_stInCenter);
        *p_xOutRadius = xInRadius;
        return;
    }

    xT = (1.0f - xInRadius / xDist) * 0.5f;
    MTH3D_M_vLinearInterpolVector(p_stOutCenter, p_stInCenter, p_stPoint, xT);
    *p_xOutRadius = (xDist + xInRadius) * 0.5f;
}

/* 0x0041b9e0 */
void GEO_xComputeSpriteRadius(GEO_tdstIndexedSprite *p_stSprite, MTH_tdxReal *p_xOutRadius)
{
    MTH2D_tdstVector *p_xDimA = p_stSprite->hSprite->d_xSizeOfSprite;
    MTH2D_tdstVector *p_xDimB = p_stSprite->hSprite->d_xDisplacementOfSprite;
    MTH_tdxReal xW = (p_xDimA->xX + p_xDimB->xX) * p_stSprite->stSize.xX;
    MTH_tdxReal xH = (p_xDimB->xY + p_xDimA->xY) * p_stSprite->stSize.xY;

    *p_xOutRadius = MTH_M_xSqrt(xW * xW + xH * xH);
}

void GEO_xComputeObjectSphereBox(
    GEO_tdstGeometricObject *p_stObj,
    MTH3D_tdstVector        *p_stCenter,
    MTH_tdxReal             *p_xRadius)
{
    long              lPoint, lElement, lSub;
    MTH3D_tdstVector *p_stPoint;
    MTH3D_tdstVector  stElCenter;
    MTH_tdxReal       xElRadius;

    p_stPoint = p_stObj->d_stListOfPoints;
    for (lPoint = 0; lPoint < p_stObj->xNbPoints; lPoint++, p_stPoint++)
        GEO_xGrowSphereWithPoint(p_stCenter, p_xRadius, p_stCenter, *p_xRadius, p_stPoint);

    for (lElement = 0; lElement < p_stObj->xNbElements; lElement++)
    {
        switch (p_stObj->d_xListOfElementsTypes[lElement])
        {
        case GEO_C_xElementSprites:
            {
                GEO_tdstElementSprite *p_stEl = (GEO_tdstElementSprite *)p_stObj->d_stListOfElements[lElement];
                for (lSub = 0; lSub < p_stEl->xNbSprites; lSub++)
                {
                    GEO_xComputeSpriteRadius(&p_stEl->d_stListOfSprites[lSub], &xElRadius);
                    stElCenter = p_stObj->d_stListOfPoints[p_stEl->d_stListOfSprites[lSub].xCenterPoint];
                    GEO_xMergeSpheres(p_stCenter, p_xRadius, p_stCenter, *p_xRadius, &stElCenter, xElRadius);
                }
            }
            break;
        case GEO_C_xElementSpheres:
            {
                GEO_tdstElementSpheres *p_stEl = (GEO_tdstElementSpheres *)p_stObj->d_stListOfElements[lElement];
                for (lSub = 0; lSub < p_stEl->xNbSpheres; lSub++)
                {
                    stElCenter = p_stObj->d_stListOfPoints[p_stEl->d_stListOfSpheres[lSub].xCenterPoint];
                    xElRadius  = p_stEl->d_stListOfSpheres[lSub].xRadius;
                    GEO_xMergeSpheres(p_stCenter, p_xRadius, p_stCenter, *p_xRadius, &stElCenter, xElRadius);
                }
            }
            break;
        }
    }
}
