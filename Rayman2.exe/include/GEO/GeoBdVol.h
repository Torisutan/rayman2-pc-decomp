#ifndef  __GEO_GEOBDVOL_H
#define __GEO_GEOBDVOL_H

struct GEO_tdstGeometricObject_;
struct POS_stCompletePosition;
struct MTH3D_tdstVector_;

/* 0x0041B4F0 */
extern void GEO_fn_vAddObjectToBox
							(
								struct GEO_tdstGeometricObject_ *	_hGeometricObject,
								struct POS_stCompletePosition *	_p_stGlobalMatrix,
								struct MTH3D_tdstVector_ *			_p_stMax,
								struct MTH3D_tdstVector_ *			_p_stMin
							);

#endif
