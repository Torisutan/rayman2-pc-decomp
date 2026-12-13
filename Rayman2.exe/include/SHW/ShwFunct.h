#ifndef __SHW_FUNCT_H__
#define __SHW_FUNCT_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "cpa_expt.h"
#include "SPO/HieHand.h"
struct GLD_tdstViewportAttributes_;

/* 0x0044C570 */
extern CPA_EXPORT void SHW_fn_vDrawShadow( struct GLD_tdstViewportAttributes_ *p_stVpt,
            HIE_tdxHandleToSuperObject hHandleOfCharacter,
            HIE_tdxHandleToSuperObject _hSprObjSector,
            long SectorDrawmask
            );

/* 0x0044C440 */
extern CPA_EXPORT void SHW_fn_vInitShadowCounter(void);

#ifdef __cplusplus
}
#endif

#endif
