#ifndef D_THROW_PRT

#ifndef PRT_SEGMTPRT_H
#define PRT_SEGMTPRT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "cpa_expt.h"

#include "PRT/PrtSyst.h"
#include "PRT/PrtSrc.h"
#include "HDL/GmtHandl.h"
#include "GEO/color.h"

typedef struct PRT_tdstSegmentParticle_
{
  MTH_tdxReal xDeathDate;
  GEO_tdstColor stPointColor;
  GEO_tdstColor stLastPointColor;
}
  PRT_tdstSegmentParticle;

typedef struct PRT_tdstSegmentCommonData_
{
  GMT_tdxHandleToGameMaterial hMaterial;
  GEO_tdstColor stPointColor;
  GEO_tdstColor stLastPointColor;
}
  PRT_tdstSegmentCommonData;

extern CPA_EXPORT void PRT_fn_vSourceGenerateSegmentParticle ( PRT_tdstParticlesSystem *_p_stParticlesSystem,
                                            PRT_tdstParticlesSource *_p_stParticlesSource,
                                            struct POS_tdstCompletePosition_ *_p_stSourceMatrix,
                                            MTH_tdxReal _xTimeT );

#ifdef __cplusplus
};
#endif

#endif
#endif
