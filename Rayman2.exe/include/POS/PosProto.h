#pragma once

#include "cpa_expt.h"
#include "POS/POS_types.h"

static __inline ACP_tdxBool POS_fn_ulIsNotScaledMatrix(POS_tdstCompletePosition *_hPosition)
{
    return (ACP_tdxBool)((_hPosition->ulType <= POS_C_ulRotationMatrixFlag ) ? TRUE : FALSE);
}

extern CPA_EXPORT void
POS_fn_vGetRotationMatrixCol2(POS_tdxHandleToPosition _hMatrix,
							  MTH3D_tdstVector *_p_stCol2);
