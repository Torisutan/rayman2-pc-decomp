#ifndef PICKING_H
#define PICKING_H

#ifdef __cplusplus
extern "C" {
#endif

#include "cpa_expt.h"

/* 0x00497160 */
extern CPA_EXPORT int PIC_bIntersectSegmentWithGeometricObject(MTH3D_tdstVector *p_stCameraPos,
                                              MTH3D_tdstVector *p_stVertex12,
                                              GEO_tdstGeometricObject *p_stObject ,
                                              PIC_tdstPickedObject *p_stPickedObject);

#ifdef __cplusplus
}
#endif

#endif
