#include "GLI/Camera.h"
#include "GLI/util.h"
#include "MTH/MTH_flt.h"
#include "GEO/GeoMem.h"
#include "GLI/Init_Gli_helpers.h"
#include "GLI/GLD.h"

/* 0x004225d0 */
void __cdecl GLI_vCopyCamera ( struct GLI_tdstCamera_ *p_stCamDest ,struct GLI_tdstCamera_ *p_stCamSource )
{
    memcpy(p_stCamDest, p_stCamSource, sizeof(struct GLI_tdstCamera_));
}

void __cdecl GLI_xSetCameraNearFar(GLI_tdstCamera *p_stCam, float xNear_unused, float xFar)
{
    (void)xNear_unused;

    p_stCam->xNear = 0.25f;

    if (xFar == 0.0f) {
        p_stCam->xFar = 100000.0f;
    } else {
        p_stCam->xFar = xFar;
    }
}

void __cdecl GLI_xGetCameraMatrix(GLI_tdstCamera *p_stCam, POS_tdstCompletePosition *p_stMatrix)
{

    *p_stMatrix = p_stCam -> stMatrix ;
}

void __cdecl GLI_xSetCameraMatrix(GLI_tdstCamera *p_stCam, POS_tdstCompletePosition *p_stMatrix)
{

    p_stCam -> stMatrix = *p_stMatrix ;
}

void __cdecl GLI_xSetCameraAspectAndRatio(GLI_tdstCamera *p_stCam, float xAlphaX, float xRatio)
{
    p_stCam->xAlphaX = xAlphaX;
    p_stCam->xRatio  = xRatio;
    p_stCam->xAlphaY = MTH_M_xMul(xAlphaX, xRatio);
}

void __cdecl GLI_xGetCameraAspectAndRatio(GLI_tdstCamera *p_stCam, float *p_xAlphaX, float *p_xRatio)
{
    *p_xAlphaX = p_stCam -> xAlphaX ;
    *p_xRatio  = p_stCam -> xRatio ;
}

void __cdecl GLI_xSetCameraRatio(GLI_tdstCamera *p_stCam, float xRatio)
{
    p_stCam->xRatio  = xRatio ;
    p_stCam->xAlphaY = MTH_M_xMul ( p_stCam->xAlphaX , xRatio ) ;
}

#include "GLD/GLD_Pub.h"
#include "GLI/Vpt3D.h"
#include "GLI/watrplan.h"
void __cdecl GLI_xSetViewportCamera ( GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, GLI_tdstCamera *p_stCam )
{
    GLD_tdstViewportAttributes      stViewAttrib;
    GLI_tdstSpecificAttributesFor3D *p_stSpecAttrib3D;

    if ( !GLD_bGetViewportAttributes( hDevice, hViewport, &stViewAttrib ) )
        return;
    p_stSpecAttrib3D = (GLI_tdstSpecificAttributesFor3D *)stViewAttrib.p_vSpecificToXD;

    if ( p_stCam != p_stSpecAttrib3D->p_stCam )
    {
        p_stSpecAttrib3D->p_stCam = p_stCam;
        GLI_xAdjustCameraToViewport ( hDevice, hViewport, p_stCam );
    }
}

void __cdecl GLI_xGetViewportCamera(short hDevice, short hViewport, struct GLI_tdstCamera_ **p_stCam)
{
    struct GLD_tdstViewportAttributes_ stViewAttrib;
    GLI_tdstSpecificAttributesFor3D *p_stSpecAttrib3D;

    if ( !GLD_bGetViewportAttributes( hDevice, hViewport, &stViewAttrib ) )
      return ;

    p_stSpecAttrib3D = (GLI_tdstSpecificAttributesFor3D *)stViewAttrib.p_vSpecificToXD;
    (*p_stCam) = p_stSpecAttrib3D->p_stCam ;
}

void __cdecl GLI_xCreateCamera(GLI_tdstCamera **h_stCam, long lCameraMode)
{
	GEO_M_CPAMalloc( *h_stCam, GLI_tdstCamera *, sizeof(GLI_tdstCamera), E_uwGEONotEnoughtMemory );

    if (*h_stCam != NULL) {

        (*h_stCam)->lCameraMode = lCameraMode;
        switch ((*h_stCam)->lCameraMode) {
        case GLI_C_lIsoCamWithDistorsion :
        case GLI_C_lIsoCamWithoutDistorsion :
            (*h_stCam)->xAlphaX = GLI_M_LongToValue( 1 ) ;
            (*h_stCam)->xAlphaY = GLI_M_LongToValue( 1 ) ;
            break ;

        case GLI_C_lPersCamWithDistorsion :
        case GLI_C_lPersCamWithoutDistorsion :
            (*h_stCam)->xAlphaX = GLI_M_PIO4 ;
            (*h_stCam)->xAlphaY = GLI_M_PIO4 ;
            break;
        default:
            break;
        }

        (*h_stCam)->xNear = 0.25f;

        (*h_stCam)->xFar = 10000.0f;
        (*h_stCam)->xRatio = GLI_M_Div((*h_stCam)->xAlphaY , (*h_stCam)->xAlphaX );
    }
}

static struct GLI_tdstCamera_ *p_stCamAntiBug;   /* 0x004A723C */

void GLI_xAdjustCameraToViewport( GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, struct GLI_tdstCamera_ *p_stCam )
{
	GLD_tdstDeviceAttributes        stDevAttrib;
	struct GLD_tdstViewportAttributes_ stViewAttrib;

	if ( !GLD_bGetDeviceAttributes( hDevice, &stDevAttrib ) )
		return;

	if ( !GLD_bGetViewportAttributes( hDevice, hViewport, &stViewAttrib ) )
		return;

	if( p_stCam == NULL )
		p_stCam = p_stCamAntiBug;
	else
		p_stCamAntiBug = p_stCam;

	GLI_xAdjustCameraToViewport2( &stDevAttrib, &stViewAttrib, p_stCam );
}

void __cdecl GLI_vGet3DVertexFromScreenPos(
			struct GLD_tdstViewportAttributes_	*p_stVpt,
			MTH3D_tdstVector			*p_stPos3D,
			MTH_tdxReal					xRatioX,
			MTH_tdxReal					xRatioY,
			MTH_tdxReal					xSize)
{

	GLI_tdst2DVertex					stPos2D, stTrans ;
	GLI_tdstSpecificAttributesFor3D		*p_stSpecAttrib3D;
	GLI_tdstCamera						*p_stCam;
	MTH_tdxReal							xScreen;
	MTH3D_tdstVector					stTemp ;
	POS_tdstCompletePosition			stMatrix, stInvMatrix ;

	stPos2D.xX = MTH_M_xMul(MTH_M_xLongToReal(p_stVpt->dwWidth), xRatioX);
	stPos2D.xY = MTH_M_xMul(MTH_M_xLongToReal(p_stVpt->dwHeight), xRatioY);

	p_stSpecAttrib3D = (GLI_tdstSpecificAttributesFor3D *)p_stVpt->p_vSpecificToXD;
	p_stCam = p_stSpecAttrib3D->p_stCam ;

	switch(p_stCam->lCameraMode)
	{
		case GLI_C_lIsoCamWithDistorsion :
		case GLI_C_lIsoCamWithoutDistorsion :
			xScreen = MTH_M_xConstFloatToReal(0.1f);
			break;

		case GLI_C_lPersCamWithDistorsion :
		case GLI_C_lPersCamWithoutDistorsion :
			xScreen = p_stCam->xScreen;
			break ;

		default:
			p_stPos3D->xX = p_stPos3D->xY = p_stPos3D->xZ = MTH_C_ZERO;
			return;
	}
	stTrans.xX = p_stCam->stTrans.xX;
	stTrans.xY = p_stCam->stTrans.xY;

	if ( xSize != 0.0 )
	{
		stTemp.xX = MTH_M_xDiv(MTH_M_xDiv(MTH_M_xSub(stPos2D.xX, stTrans.xX), p_stCam->stScale.xX), xSize);
		stTemp.xY = MTH_M_xDiv(MTH_M_xDiv(MTH_M_xSub(stPos2D.xY, stTrans.xY), p_stCam->stScale.xY), xSize);
		stTemp.xZ = MTH_M_xMul(MTH_M_xDiv(MTH_M_xAdd(xSize, MTH_C_ONE), xSize), xScreen);
	}
	else
	{
		stTemp.xX = MTH_M_xDiv(MTH_M_xSub(stPos2D.xX, stTrans.xX), p_stCam->stScale.xX);
		stTemp.xY = MTH_M_xDiv(MTH_M_xSub(stPos2D.xY, stTrans.xY), p_stCam->stScale.xY);
		stTemp.xZ = MTH_C_ZERO;
	}

	GLI_xGetCameraMatrix ( p_stCam , &stMatrix );
	POS_fn_vInvertMatrix ( &stInvMatrix , &stMatrix );
	POS_fn_vMulMatrixVertex ( p_stPos3D , &stInvMatrix , &stTemp );
}

void GLI_xAdjustCameraToViewport2 ( GLD_tdstDeviceAttributes *p_stDev,
                               GLD_tdstViewportAttributes *p_stVpt,
                               struct GLI_tdstCamera_ *p_stCam )
{
    MTH_tdxReal xWidth, xHeight, xWidthScaled, xHeightScaled;
    MTH_tdxReal xScaleX, xScaleY, xTanX, xTanY, xHalf, xAlpha;
    MTH_tdxReal xD, xE, xE2, xI, xInv, xSin, xCos;
    unsigned long ulHalf;

    xWidth        = MTH_M_xLongToReal(p_stVpt->dwWidth);
    xWidthScaled  = p_stDev->xInvPixelDimensionX * xWidth;
    xHeight       = MTH_M_xLongToReal(p_stVpt->dwHeight);
    xHeightScaled = p_stDev->xInvPixelDimensionY * xHeight;

    xHalf = xWidth * 0.5f;
    p_stCam->stTrans.xX = xHalf + p_stVpt->iOffsetPosX;
    xHalf = xHeight * 0.5f;
    p_stCam->stTrans.xY = xHalf + p_stVpt->iOffsetPosY;

    switch (p_stCam->lCameraMode)
    {
    case GLI_C_lIsoCamWithoutDistorsion:
        xAlpha = p_stCam->xAlphaX;
        p_stCam->xAlphaY = p_stCam->xAlphaX;
        p_stCam->xScreen = 0.0f;
        xScaleX = MTH_M_xNeg(MTH_C_ONE / (p_stDev->xInvPixelDimensionX * xAlpha));
        p_stCam->stScale.xX = xScaleX;
        p_stCam->stNormPlaneUp.xZ    = 0.0f;
        p_stCam->stNormPlaneDown.xZ  = 0.0f;
        p_stCam->stNormPlaneLeft.xZ  = 0.0f;
        p_stCam->stNormPlaneRight.xZ = 0.0f;
        p_stCam->stNormPlaneLeft.xY  = 0.0f;
        p_stCam->stNormPlaneRight.xY = 0.0f;
        p_stCam->stNormPlaneDown.xX  = 0.0f;
        p_stCam->stNormPlaneUp.xX    = 0.0f;
        p_stCam->stNormPlaneLeft.xX  = -1.0f;
        p_stCam->stNormPlaneUp.xY    = -1.0f;
        xScaleY = MTH_M_xNeg(MTH_C_ONE / (p_stDev->xInvPixelDimensionY * xAlpha));
        p_stCam->stScale.xY = xScaleY;
        p_stCam->stNormPlaneRight.xX = 1.0f;
        p_stCam->stNormPlaneDown.xY  = 1.0f;
        xD = -(xWidth / xScaleX);
        p_stCam->xDistPlaneLeft = p_stCam->xDistPlaneRight = xD * 0.5f;
        xD = -(xHeight / xScaleY);
        p_stCam->xDistPlaneDown = p_stCam->xDistPlaneUp = xD * 0.5f;
        return;

    case GLI_C_lIsoCamWithDistorsion:
        p_stCam->xScreen = 0.0f;

        xScaleX = MTH_M_xNeg(xWidth / (p_stDev->xInvPixelDimensionX
                                       * (p_stCam->xAlphaX * MTH_M_xLongToReal(p_stVpt->dwWidth))));
        p_stCam->stScale.xX = xScaleX;
        p_stCam->stNormPlaneUp.xZ    = 0.0f;
        p_stCam->stNormPlaneDown.xZ  = 0.0f;
        p_stCam->stNormPlaneLeft.xZ  = 0.0f;
        p_stCam->stNormPlaneRight.xZ = 0.0f;
        p_stCam->stNormPlaneLeft.xY  = 0.0f;
        p_stCam->stNormPlaneRight.xY = 0.0f;
        p_stCam->stNormPlaneDown.xX  = 0.0f;
        p_stCam->stNormPlaneUp.xX    = 0.0f;
        p_stCam->stNormPlaneLeft.xX  = -1.0f;
        p_stCam->stNormPlaneUp.xY    = -1.0f;
        xScaleY = MTH_M_xNeg(xHeight / (p_stDev->xInvPixelDimensionY
                                        * (p_stCam->xAlphaY * MTH_M_xLongToReal(p_stVpt->dwHeight))));
        p_stCam->stScale.xY = xScaleY;
        p_stCam->stNormPlaneRight.xX = 1.0f;
        p_stCam->stNormPlaneDown.xY  = 1.0f;
        xD = -(xWidth / xScaleX);
        p_stCam->xDistPlaneLeft = p_stCam->xDistPlaneRight = xD * 0.5f;
        xD = -(xHeight / xScaleY);
        p_stCam->xDistPlaneDown = p_stCam->xDistPlaneUp = xD * 0.5f;
        return;

    case GLI_C_lPersCamWithoutDistorsion:
        xTanX = MTH_M_xTan(p_stCam->xAlphaX * 0.5f);
        p_stCam->xScreen = (MTH_tdxReal)(1.0 / xTanX)
                         * (p_stDev->xInvPixelDimensionX * MTH_M_xLongToReal(p_stVpt->dwWidth) * 0.5f);
        p_stCam->stScale.xX = (xWidth / MTH_M_xLongToReal(p_stVpt->dwWidth))
                            * MTH_M_xNeg(MTH_C_ONE / p_stDev->xInvPixelDimensionX);
        xTanY = MTH_M_xTan(p_stCam->xAlphaY * 0.5f);
        p_stCam->stScale.xY = MTH_M_xNeg(xHeight / ((p_stCam->xScreen + p_stCam->xScreen) * xTanY));

        ulHalf = p_stVpt->dwWidth >> 1;
        xI = MTH_M_xLongToReal((long)(p_stVpt->dwClipRightInPix - p_stVpt->iOffsetPosX - ulHalf));
        p_stCam->stNormPlaneLeft.xY = 0.0f;
        xD = MTH_M_xLongToReal(ulHalf) / xTanX;
        xInv = MTH_C_ONE / MTH_M_xSqrt(xI * xI + xD * xD);
        p_stCam->stNormPlaneLeft.xX = -(xInv * xD);
        p_stCam->stNormPlaneLeft.xZ = -(xI * xInv);
        xI = MTH_M_xLongToReal((long)((p_stVpt->dwWidth >> 1) - p_stVpt->dwClipLeftInPix + p_stVpt->iOffsetPosY));
        p_stCam->stNormPlaneRight.xY = 0.0f;
        xInv = MTH_C_ONE / MTH_M_xSqrt(xI * xI + xD * xD);
        p_stCam->stNormPlaneRight.xX = xInv * xD;
        p_stCam->stNormPlaneRight.xZ = -(xI * xInv);

        ulHalf = p_stVpt->dwHeight >> 1;
        xI = MTH_M_xLongToReal((long)(p_stVpt->dwClipBottomInPix - p_stVpt->iOffsetPosY - ulHalf));
        p_stCam->stNormPlaneDown.xX = 0.0f;
        xE = MTH_M_xLongToReal(ulHalf) / xTanY;
        xE2 = xE * xE;
        xInv = MTH_C_ONE / MTH_M_xSqrt(xI * xI + xE2);
        p_stCam->stNormPlaneDown.xY = -(xInv * xE);
        p_stCam->stNormPlaneDown.xZ = -(xI * xInv);
        xI = MTH_M_xLongToReal((long)((p_stVpt->dwHeight >> 1) - p_stVpt->dwClipTopInPix + p_stVpt->iOffsetPosY));
        p_stCam->stNormPlaneUp.xX = 0.0f;
        xInv = MTH_C_ONE / MTH_M_xSqrt(xI * xI + xE2);
        p_stCam->stNormPlaneUp.xY = xInv * xE;
        p_stCam->stNormPlaneUp.xZ = -(xI * xInv);
        break;

    case GLI_C_lPersCamWithDistorsion:
        xHalf = p_stCam->xAlphaX * 0.5f;
        p_stCam->xScreen = (MTH_tdxReal)(1.0 / MTH_M_xTan(xHalf)) * (xWidthScaled * 0.5f);
        xAlpha = MTH_M_xATan(xHeightScaled / (p_stCam->xScreen + p_stCam->xScreen));
        xAlpha = xAlpha + xAlpha;
        p_stCam->xAlphaY = xAlpha;
        p_stCam->stScale.xX = MTH_M_xNeg(MTH_C_ONE / p_stDev->xInvPixelDimensionX);
        p_stCam->stNormPlaneLeft.xY  = 0.0f;
        p_stCam->stNormPlaneRight.xY = 0.0f;
        p_stCam->stNormPlaneUp.xX    = 0.0f;
        p_stCam->stNormPlaneDown.xX  = 0.0f;
        p_stCam->stScale.xY = MTH_M_xNeg(MTH_C_ONE / p_stDev->xInvPixelDimensionY);
        p_stCam->stNormPlaneRight.xZ = p_stCam->stNormPlaneLeft.xZ = -MTH_M_xSin(xHalf);
        xCos = -MTH_M_xCos(xHalf);
        p_stCam->stNormPlaneLeft.xX  = xCos;
        p_stCam->stNormPlaneRight.xX = -xCos;
        xHalf = xAlpha * 0.65f;
        xSin = -MTH_M_xSin(xHalf);
        p_stCam->stNormPlaneUp.xZ = xSin;
        xCos = MTH_M_xCos(xHalf);
        p_stCam->stNormPlaneUp.xY = xCos;
        xCos = -xCos;
        xInv = MTH_C_ONE / MTH_M_xSqrt(xCos * xCos + xSin * xSin);
        p_stCam->stNormPlaneDown.xY = xInv * xCos;
        p_stCam->stNormPlaneDown.xZ = xInv * xSin;
        break;

    default:
        return;
    }

    p_stCam->xDistPlaneUp    = 0.0f;
    p_stCam->xDistPlaneDown  = 0.0f;
    p_stCam->xDistPlaneRight = 0.0f;
    p_stCam->xDistPlaneLeft  = 0.0f;
}
#include "GEO/GeoObj.h"
#include "GLI/Object.h"
#include "GLI/mater_st.h"
#include "GLI/u_Draw.h"
#include "SCT/Sector.h"
#include "GLI/Proj.h"

unsigned short __cdecl GLI_vAdjustCameraToMirror(struct GEO_tdstGeometricObject_ *p_stObj,
                                                        POS_tdstCompletePosition *p_stMatA,
                                                        POS_tdstCompletePosition *p_stMatB,
                                                        GLI_tdstCamera *p_stCam,
                                                        GLD_tdstViewportAttributes *p_stRect,
                                                        unsigned long ulFlags)
{
    float          afPtCam[12];
    float          afPtXf[16];
    float          afPtClip[20];
    float          afPtScr[20];
    unsigned long  aulMat[22];
    unsigned char  aucFlag[4];
    float         *pfVar8;
    float          fZMin;
    float          fZClip;
    float          fThr;
    float          fMinX;
    float          fMaxX;
    float          fMinY;
    float          fMaxY;
    float          xMinXB;
    float          xMaxXB;
    float          xMinYB;
    float          xMaxYB;
    float          xSel;
    long           lSel;
    long           lSelIdx;
    short          sIdx;
    short          sPtCount;
    int            iVar9;
    int            iVar12;
    int            iNext;
    int            iPrev;
    int            iOut;
    int            iInside;
    int            nPts;
    unsigned char  ucSinus;
    float          fT;
    float          fStatA;
    float          fStatB;

    xMinXB = (float)p_stRect->dwClipLeftInPix;
    xMaxXB = (float)p_stRect->dwClipRightInPix;
    xMinYB = (float)p_stRect->dwClipTopInPix;
    xMaxYB = (float)p_stRect->dwClipBottomInPix;

    sPtCount = p_stObj->xNbPoints;
    sIdx = sPtCount;
    pfVar8 = afPtCam;
    iVar9 = 4;
    do {
        sIdx = (short)(sIdx - 1);
        GEO_vGetPointOfObject(p_stObj, (MTH3D_tdstVector *)pfVar8, sIdx);
        pfVar8 += 3;
        iVar9--;
    } while (iVar9 != 0);
    POS_fn_vSetIdentityMatrix((POS_tdstCompletePosition *)aulMat);
    POS_fn_vMulMatrixMatrix((POS_tdstCompletePosition *)aulMat,
                            p_stMatB,
                            p_stMatA);
    GLI_PC_vTransformPointsByObject(4, afPtCam, afPtXf, aulMat);

    fZMin = p_stCam->xFar;
    ucSinus = g_cSinusEffectState;
    pfVar8 = afPtXf + 2;
    lSelIdx = 0;
    iVar9 = 4;
    do {
        if ((((ucSinus == 1) && ((ulFlags & GLI_C_lHasNotSinusEffect) == 0)) ||
             ((ucSinus == 2) && ((ulFlags & GLI_C_lHasNotSinusEffect) != 0))) ||
            (ucSinus == 3)) {
            GLI_PC_fn_vOffsetPointBySinusEffect(pfVar8 - 2);
            ucSinus = g_cSinusEffectState;
        }
        if (*pfVar8 <= fZMin) {
            fZMin = *pfVar8;
        }
        if (p_stCam->xNear <= *pfVar8) {
            aucFlag[lSelIdx] = 0;
        } else {
            aucFlag[lSelIdx] = 1;
        }
        pfVar8 += 4;
        lSelIdx++;
        iVar9--;
    } while (iVar9 != 0);
    fThr = p_stCam->xNear;
    if (fZMin <= fThr) {
        fZMin = fThr;
    }
    p_stCam->xNear = fZMin;
    fZClip = fZMin;

    iInside = (aucFlag[0] == 0) && (aucFlag[1] == 0) && (aucFlag[2] == 0) && (aucFlag[3] == 0);

    if (!iInside) {

        if ((aucFlag[0] != 0) && (aucFlag[1] != 0) && (aucFlag[2] != 0) && (aucFlag[3] != 0)) {
            return (unsigned short)((unsigned short)aucFlag[1] << 8);
        }

        nPts = 0;
        iVar12 = 1;
        pfVar8 = afPtXf;
        iVar9 = 4;
        do {
            if (aucFlag[iVar12 - 1] == 0) {
                iOut = nPts;
                afPtClip[iOut * 4]     = pfVar8[0];
                afPtClip[iOut * 4 + 1] = pfVar8[1];
                afPtClip[iOut * 4 + 2] = pfVar8[2];
                nPts++;
            } else {
                iNext = iVar12 & 3;
                if (aucFlag[iNext] == 0) {
                    iOut = nPts;
                    fT = (fZClip - pfVar8[2]) / afPtXf[iNext * 4 + 2];
                    nPts++;
                    afPtClip[iOut * 4]     = afPtXf[iNext * 4] * fT + pfVar8[0];
                    afPtClip[iOut * 4 + 1] = afPtXf[iNext * 4 + 1] * fT + pfVar8[1];
                    afPtClip[iOut * 4 + 2] = fZClip;
                }
                iPrev = (iVar12 + 2) & 3;
                if (aucFlag[iPrev] == 0) {
                    iOut = nPts;
                    fT = (fZClip - pfVar8[2]) / afPtXf[iPrev * 4 + 2];
                    afPtClip[iOut * 4]     = afPtXf[iPrev * 4] * fT + pfVar8[0];
                    afPtClip[iOut * 4 + 1] = afPtXf[iPrev * 4 + 1] * fT + pfVar8[1];
                    afPtClip[iOut * 4 + 2] = fZClip;
                    nPts++;
                }
            }
            iVar12++;
            pfVar8 += 4;
            iVar9--;
        } while (iVar9 != 0);
        /* 0x42348D */
        GLI_xSerialProjection(p_stCam, nPts, afPtClip, afPtScr);
        fMinX = xMaxXB;
        fMaxX = xMinXB;
        fMinY = xMaxYB;
        fMaxY = xMinXB;
        if (0 < nPts) {
            pfVar8 = afPtScr + 1;
            iVar9 = nPts;
            do {
                if (pfVar8[-1] < fMinX) {
                    fMinX = pfVar8[-1];
                }
                if (fMaxX < pfVar8[-1]) {
                    fMaxX = pfVar8[-1];
                }
                if (*pfVar8 < fMinY) {
                    fMinY = *pfVar8;
                }
                if (fMaxY < *pfVar8) {
                    fMaxY = *pfVar8;
                }
                pfVar8 += 4;
                iVar9--;
            } while (iVar9 != 0);
        }
        if ((fMinX >= fMaxX) && (fMinX != fMaxX)) {
            fStatA = fMinX;
            fStatB = fMaxX;
            return (unsigned short)((((fStatA < fStatB) ? 1UL : 0UL) << 8) |
                                    (((fStatA != fStatA || fStatB != fStatB) ? 1UL : 0UL) << 10) |
                                    (((fStatA == fStatB) ? 1UL : 0UL) << 14));
        }
        if ((fMinY >= fMaxY) && (fMinY != fMaxY)) {
            fStatA = fMinY;
            fStatB = fMaxY;
            return (unsigned short)((((fStatA < fStatB) ? 1UL : 0UL) << 8) |
                                    (((fStatA != fStatA || fStatB != fStatB) ? 1UL : 0UL) << 10) |
                                    (((fStatA == fStatB) ? 1UL : 0UL) << 14));
        }
        fMinX = fMinX - 1.0f;
        fMaxX = fMaxX + 1.0f;
        fMinY = fMinY - 1.0f;
        fMaxY = fMaxY + 1.0f;
        if (fMinX < xMinXB) {
            fMinX = xMinXB;
        }
        if (xMaxXB < fMaxX) {
            fMaxX = xMaxXB;
        }
        if (fMinY < xMinYB) {
            fMinY = xMinYB;
        }
        xSel = fMaxY;
        if (xMaxYB < fMaxY) {
            xSel = xMaxYB;
        }
        p_stRect->dwClipLeftInPix = (long)fMinX;
        p_stRect->dwClipRightInPix = (long)fMaxX;
        p_stRect->dwClipTopInPix = (long)fMinY;
        lSel = (long)xSel;
        p_stRect->dwClipBottomInPix = lSel;
        return (unsigned short)((((unsigned long)lSel) & 0xff00UL) | 1UL);
    } else {
        GLI_xSerialProjection(p_stCam, 4, afPtXf, afPtScr);
        fMinX = xMaxXB;
        fMaxX = xMinXB;
        fMinY = xMaxYB;
        fMaxY = xMinXB;

        pfVar8 = afPtScr + 1;
        iVar9 = 4;
        do {
            if (pfVar8[-1] < fMinX) {
                fMinX = pfVar8[-1];
            }
            if (fMaxX < pfVar8[-1]) {
                fMaxX = pfVar8[-1];
            }
            if (*pfVar8 < fMinY) {
                fMinY = *pfVar8;
            }
            if (fMaxY < *pfVar8) {
                fMaxY = *pfVar8;
            }
            pfVar8 += 4;
            iVar9--;
        } while (iVar9 != 0);
        if ((fMinX >= fMaxX) && (fMinX != fMaxX)) {
            fStatA = fMinX;
            fStatB = fMaxX;
            return (unsigned short)((((fStatA < fStatB) ? 1UL : 0UL) << 8) |
                                    (((fStatA != fStatA || fStatB != fStatB) ? 1UL : 0UL) << 10) |
                                    (((fStatA == fStatB) ? 1UL : 0UL) << 14));
        }
        if ((fMinY >= fMaxY) && (fMinY != fMaxY)) {
            fStatA = fMinY;
            fStatB = fMaxY;
            return (unsigned short)((((fStatA < fStatB) ? 1UL : 0UL) << 8) |
                                    (((fStatA != fStatA || fStatB != fStatB) ? 1UL : 0UL) << 10) |
                                    (((fStatA == fStatB) ? 1UL : 0UL) << 14));
        }
        fMinX = fMinX - 1.0f;
        fMaxX = fMaxX + 1.0f;
        fMinY = fMinY - 1.0f;
        fMaxY = fMaxY + 1.0f;
        if (fMinX < xMinXB) {
            fMinX = xMinXB;
        }
        if (xMaxXB < fMaxX) {
            fMaxX = xMaxXB;
        }
        if (fMinY < xMinYB) {
            fMinY = xMinYB;
        }
        xSel = fMaxY;
        if (xMaxYB < fMaxY) {
            xSel = xMaxYB;
        }
        p_stRect->dwClipLeftInPix = (long)fMinX;
        p_stRect->dwClipRightInPix = (long)fMaxX;
        p_stRect->dwClipTopInPix = (long)fMinY;
        lSel = (long)xSel;
        p_stRect->dwClipBottomInPix = lSel;
        return (unsigned short)((((unsigned long)lSel) & 0xff00UL) | 1UL);
    }
}
