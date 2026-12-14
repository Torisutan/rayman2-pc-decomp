#include "GLI/Camera.h"
#include "MTH/MTH_fopt.h"
#include "GLI/GLI_BigGlobals.h"

#include "GLD/GLD_Pub.h"
#include "GLI/Vpt3D.h"

void __cdecl GLI_xSerialProjectionNoTrans  (	struct GLI_tdstCamera_ *p_stCam ,
								long lNbOfVertex ,
								struct GLI_tdstAligned3DVector_ *p_stSource ,
								struct GLI_tdstAligned2DVector_ *p_stDest )
{
    GLI_tdstAligned2DVector *p_stLast;
    MTH_tdxReal              xClip;
    MTH_tdxReal              xInter;
    MTH_tdxReal              xInv;

    p_stLast = p_stDest + lNbOfVertex;
    xClip = 8000.0f;
    for (; p_stDest < p_stLast; p_stDest++, p_stSource++)
    {
        if (*(long *)&p_stSource->xZ < *(long *)&p_stCam->xNear)
        {
            *(unsigned long *)&p_stDest->xOoZ |= 0x80000000;
            *(unsigned long *)&p_stDest->xX = (~*(unsigned long *)&p_stSource->xX & 0x80000000) | *(unsigned long *)&xClip;
            *(unsigned long *)&p_stDest->xY = (~*(unsigned long *)&p_stSource->xY & 0x80000000) | *(unsigned long *)&xClip;
        }
        else
        {
            xInv = MTH_fn_fInverseOpt(p_stSource->xZ);
            p_stDest->xOoZ = xInv;
            xInter = p_stCam->xScreen * xInv;
            p_stDest->xOoZ = xInv * 0.25f;
            p_stDest->xX = p_stCam->stScale.xX * xInter * p_stSource->xX;
            p_stDest->xY = p_stSource->xY * p_stCam->stScale.xY * xInter;
        }
    }
}

void __cdecl GLI_xSerialProjection ( struct GLI_tdstCamera_ *p_stCam ,
                        long lNbOfVertex ,
                        struct GLI_tdstAligned3DVector_  *p_stSource ,
                        struct GLI_tdstAligned2DVector_  *p_stDest )
{
    GLI_tdstAligned2DVector *p_stLast;
    MTH_tdxReal              xClip;
    MTH_tdxReal              xInter;
    MTH_tdxReal              xInv;
    long                     lIndex;

    p_stLast = p_stDest + lNbOfVertex;
    xClip = 8000.0f;
    switch (p_stCam->lCameraMode)
    {
    case GLI_C_lPersCamWithDistorsion:
    case GLI_C_lPersCamWithoutDistorsion:
        for (; p_stDest < p_stLast; p_stDest++, p_stSource++)
        {
            if (*(long *)&p_stSource->xZ < *(long *)&p_stCam->xNear)
            {
                *(unsigned long *)&p_stDest->xOoZ |= 0x80000000;
                *(unsigned long *)&p_stDest->xX = (~*(unsigned long *)&p_stSource->xX & 0x80000000) | *(unsigned long *)&xClip;
                *(unsigned long *)&p_stDest->xY = (~*(unsigned long *)&p_stSource->xY & 0x80000000) | *(unsigned long *)&xClip;
            }
            else
            {
                xInv = MTH_fn_fInverseOpt(p_stSource->xZ);
                p_stDest->xOoZ = xInv;
                xInter = p_stCam->xScreen * xInv;
                p_stDest->xOoZ = xInv * 0.25f;
                p_stDest->xX = p_stCam->stScale.xX * xInter * p_stSource->xX + p_stCam->stTrans.xX;
                p_stDest->xY = p_stCam->stScale.xY * p_stSource->xY * xInter + p_stCam->stTrans.xY;
            }
        }
        break;
    case GLI_C_lIsoCamWithDistorsion:
    case GLI_C_lIsoCamWithoutDistorsion:
        for (lIndex = 0; lIndex < lNbOfVertex; lIndex++)
        {
            if (p_stSource[lIndex].xZ < p_stCam->xNear)
                continue;
            p_stDest[lIndex].xOoZ = 1.0f;
            p_stDest[lIndex].xX = p_stCam->stScale.xX * p_stSource[lIndex].xX + p_stCam->stTrans.xX;
            p_stDest[lIndex].xY = p_stCam->stScale.xY * p_stSource[lIndex].xY + p_stCam->stTrans.xY;
        }
        break;
    }
}
