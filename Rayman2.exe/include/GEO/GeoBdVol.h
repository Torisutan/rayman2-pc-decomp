#ifndef  __GEO_GEOBDVOL_H
#define __GEO_GEOBDVOL_H

#include "cpa_expt.h"
#include "GEO/GeoObj.h"
#include "MTH/MTH3D.h"

/* 0x0041B4F0 */
extern CPA_EXPORT void GEO_fn_vAddObjectToBox
							(
								ACP_tdxHandleOfObject			_hGeometricObject,
								POS_tdstCompletePosition*		_p_stGlobalMatrix,
								MTH3D_tdstVector*				_p_stMax,
								MTH3D_tdstVector*				_p_stMin
							);

/* 0x0041B4E0 */
extern CPA_EXPORT void GEO_fn_vInitBoundingVolumeMaterial
							(
								void
							);

static __inline
void GEO_fn_vSetMaxPointOfParallelBox( GEO_tdxHandleToParallelBox _hParallelBox, MTH3D_tdstVector* _p_stPoint)
{
	MTH3D_M_vCopyVector( &(_hParallelBox->stMaxPoint), _p_stPoint);
}

static __inline
void GEO_fn_vSetMinPointOfParallelBox(GEO_tdxHandleToParallelBox _hParallelBox,MTH3D_tdstVector* _p_stPoint)
{
	MTH3D_M_vCopyVector( & (_hParallelBox -> stMinPoint ), _p_stPoint );
}

static __inline
MTH3D_tdstVector * GEO_fn_pGetMaxPointOfParallelBox( GEO_tdxHandleToParallelBox _hParallelBox)
{
	return &(_hParallelBox->stMaxPoint);
}

static __inline
MTH3D_tdstVector * GEO_fn_pGetMinPointOfParallelBox( GEO_tdxHandleToParallelBox _hParallelBox)
{
    return &(_hParallelBox->stMinPoint);
}

static __inline
MTH3D_tdstVector *GEO_fn_pGetCenterPointOfBoundingSphere( GEO_tdxHandleToBoundingSphere _hBoundingSphere)
{
	return &(_hBoundingSphere->stCenterPoint);
}

static __inline
MTH_tdxReal GEO_fn_xGetRadiusOfBoundingSphere(GEO_tdxHandleToBoundingSphere _hBoundingSphere)
{
	return(_hBoundingSphere->xRadius);
}

#endif
