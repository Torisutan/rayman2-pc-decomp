#ifndef D_THROW_PRT

#ifndef PRT_POINTPRT_H
#define PRT_POINTPRT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "cpa_expt.h"

#include "PRT/PrtSyst.h"
#include "PRT/PrtSrc.h"
#include "HDL/GmtHandl.h"

typedef struct PRT_tdstPointParticle_
{
  MTH_tdxReal xBirthDate;
}
  PRT_tdstPointParticle;

typedef struct PRT_tdstPointCommonData_
{
  GMT_tdxHandleToGameMaterial hMaterial;
}
  PRT_tdstPointCommonData;

extern CPA_EXPORT void PRT_fn_vSourceGeneratePointParticle ( PRT_tdstParticlesSystem *_p_stParticlesSystem,
                                            PRT_tdstParticlesSource *_p_stParticlesSource,
                                            struct POS_tdstCompletePosition_ *_p_stSourceMatrix,
                                            MTH_tdxReal _xTimeT );

#ifdef __cplusplus
};
#endif

#endif
#endif
