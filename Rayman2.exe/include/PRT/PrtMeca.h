#ifndef D_THROW_PRT

#ifndef PRT_PRTMECA_H
#define PRT_PRTMECA_H

#ifdef __cplusplus
extern "C" {
#endif

#include "cpa_expt.h"

extern CPA_EXPORT void PRT_fn_vSourceGenerateParticle
						(
							PRT_tdstParticlesSystem *_p_stParticlesSystem,
                            PRT_tdstParticlesSource *_p_stParticlesSource,
                            struct POS_tdstCompletePosition_ *_p_stSourceMatrix,
                            MTH_tdxReal _xTimeT
						);

#ifdef __cplusplus
}
#endif

#endif

#endif
