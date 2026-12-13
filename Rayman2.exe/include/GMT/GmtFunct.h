#ifndef __GMTFUNCT_H__
#define __GMTFUNCT_H__

#include "ACP/ACP_types.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "cpa_expt.h"

#ifdef  __cplusplus
extern "C" {
#endif

extern CPA_EXPORT ACP_tdxHandleOfMaterial GMT_fn_hGetVisualMaterial(GMT_tdxHandleToGameMaterial _hGameMat);

extern CPA_EXPORT void GMT_fn_vSetVisualMaterial(GMT_tdxHandleToGameMaterial _hGameMat,
												 ACP_tdxHandleOfMaterial _hVisualMat);

extern CPA_EXPORT DNM_tdxHandleToMecMatCharacteristics GMT_fn_hGetMechanicsMaterial(GMT_tdxHandleToGameMaterial _hGameMat);

/* 0x0042DE40 */
extern CPA_EXPORT void GMT_fn_vSetMechanicsMaterial(GMT_tdxHandleToGameMaterial _hGameMat,
													DNM_tdxHandleToMecMatCharacteristics _hMechanicsMat);

extern CPA_EXPORT SND_tdxHandleToSoundMaterial GMT_fn_hGetSoundMaterial(GMT_tdxHandleToGameMaterial _hGameMat);

extern CPA_EXPORT GMT_tdxHandleToCollideMaterial GMT_fn_hGetCollideMaterial(GMT_tdxHandleToGameMaterial _hGameMat);

extern CPA_EXPORT GMT_tdxMask GMT_fn_hGetCollideMaterialIdentifier(GMT_tdxHandleToCollideMaterial _hCollideMat);

#ifdef __cplusplus
}
#endif

#endif
