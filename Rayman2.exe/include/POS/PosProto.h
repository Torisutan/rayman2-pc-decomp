#pragma once

#include "cpa_expt.h"
#include "POS/POS_types.h"

static __inline ACP_tdxBool POS_M_xIsIdentity (POS_tdxHandleToPosition _hPosition)
{
	return (ACP_tdxBool)((_hPosition->ulType == POS_C_ulIdentityMatrixFlag) ? TRUE : FALSE);
}

static __inline ACP_tdxBool POS_fn_ulIsNotScaledMatrix(POS_tdstCompletePosition *_hPosition)
{
    return (ACP_tdxBool)((_hPosition->ulType <= POS_C_ulRotationMatrixFlag ) ? TRUE : FALSE);
}

/* 0x00510BA0 */
extern POS_tdstCompletePosition *POS_g_p_stIdentityMatrix;

#define POS_fn_ulIsIdentityMatrix(_hMatrix)		((unsigned long)POS_M_xIsIdentity(_hMatrix))

extern CPA_EXPORT void
POS_fn_vGetRotationMatrixCol2(POS_tdxHandleToPosition _hMatrix,
							  MTH3D_tdstVector *_p_stCol2);
