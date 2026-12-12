#ifndef RAYMAN2_SPO_HIEMTSTK_H
#define RAYMAN2_SPO_HIEMTSTK_H

#include "cpa_expt.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "GEO/GEO_types.h"

#ifdef  __cplusplus
extern "C" {
#endif

#if defined(U64) || defined(NITRO)
	#define HIE_C_lMaxMatrixInStack	20
#else
	#define HIE_C_lMaxMatrixInStack	50
#endif

#define HIE_C_lStackFull 200
#define HIE_C_lStackEmpty 201

#define OK 1
#define NOK 0

#define GEO_M_vCopyMatrix(a,b) {POS_fn_vCopyMatrix((a),(b));}

extern CPA_EXPORT ACP_tdxBool
HIE_fn_bInitCameraMatrixStack(GLD_tdxHandleToViewportAttributes _hVpt);

extern CPA_EXPORT ACP_tdxBool
HIE_fn_bPushOnCameraMatrixStack(GEO_tdxHandleToMatrix _hMatrix);

extern CPA_EXPORT ACP_tdxBool
HIE_fn_bPopOnCameraMatrixStack();

#ifdef  __cplusplus
}
#endif

#endif
