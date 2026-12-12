#pragma once

#include "ACP/ACP_types.h"
#include "MTH/MTH_types.h"
#include "GMT/GMT_types.h"

typedef MTH_tdxReal GLI_tdxUVValue ;

typedef struct ACP_tdst2DUVValues_
{
	GLI_tdxUVValue xU;
	GLI_tdxUVValue xV;
}
ACP_tdst2DUVValues ;

typedef struct GEO_tdstFaceMapDescriptor_
{
    ACP_tdst2DUVValues stUVValues[3];
	GMT_tdxHandleToGameMaterial hMaterial;
} GEO_tdstFaceMapDescriptor ;

extern void
GEO_xGetFaceMapDescriptorGameMaterial ( ACP_tdxHandleOfFMD  hFmd ,
							        GMT_tdxHandleToGameMaterial  *p_hMaterial);
