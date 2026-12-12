#ifndef __PCS_FUNCT_H__
#define __PCS_FUNCT_H__

#include "PCS/PCS_Hdl.h"

struct GEO_tdstGeometricObject_;

extern struct GEO_tdstGeometricObject_ * PCS_fn_hGetGeoObjOfPhysicalCollSet(
                                          unsigned char                   ucZoneType,
                                          PCS_tdxHandleToPhysicalCollSet  hPhyCollSet);

#endif
