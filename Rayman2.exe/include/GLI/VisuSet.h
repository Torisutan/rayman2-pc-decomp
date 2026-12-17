#ifndef GLI_VISUSET_H
#define GLI_VISUSET_H

#include "MTH/MTH3D.h"
#include "ISI/ISI_Ext.h"

  typedef struct GEO_tdstVisualSet_ *GEO_tdxHandleToVisualSet;

#include "cpa_expt.h"

/* 0x0042AE70 */
GEO_tdxHandleToVisualSet GLI_p_stCreateTMPVisualSet ( long lNbLOD);

/* 0x0042AF20 */
struct GEO_tdstGeometricObject_  *GLI_hGetVisualSetGeometricForADistance( GEO_tdxHandleToVisualSet p_stVSE, MTH_tdxReal xThreshold );

/* 0x0042AEF0 */
extern CPA_EXPORT void   GLI_vGetVisualSetLOD ( void *p_stVisualSet, long lNumberOfLodToGet, MTH_tdxReal *p_xThreshold, struct GEO_tdstGeometricObject_ **h_stObject );

/* 0x0042AF60 */
extern CPA_EXPORT long   GLI_lGetVisualSetNumbertOfLOD ( GEO_tdxHandleToVisualSet p_stVisualSet );

extern CPA_EXPORT void   GLI_lSendVisualSetToViewport( struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstVisualSet_ *p_stVisualSet, MTH_tdxReal xDistance, long lDrawModeMask );
extern CPA_EXPORT void   GLI_lSendVisualSetToViewport2( struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstVisualSet_ *p_stVisualSet, MTH3D_tdstVector *p_xCenter, long lDrawModeMask );

extern CPA_EXPORT void   GLI_lSendVisualSetToViewportBV2( struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstVisualSet_ *p_stVisualSet, MTH3D_tdstVector *p_xCenter, MTH_tdxReal xRadiusOfSphere, long lDrawModeMask);

extern CPA_EXPORT void   GLI_lSendVisualSetToViewportWithRLI2( struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstVisualSet_ *p_stVisualSet, MTH3D_tdstVector *p_xCenter, long lDrawModeMask, ACP_tdxHandleToRadiosity hISI);

/* 0x0042B2B0 */
extern CPA_EXPORT ACP_tdxHandleToRadiosity GLI_hGetRLI ( GEO_tdxHandleToVisualSet hVisualSet, unsigned char ucIndex ) ;

/* 0x0042B2D0 */
extern CPA_EXPORT ACP_tdxHandleToRadiosity GLI_hComputeBlendRLI (GEO_tdxHandleToVisualSet hVisualSet, unsigned char ucIndex1, unsigned char ucIndex2, ACP_tdxIndex xNumISILOD,MTH_tdxReal xPercent) ;

#endif
