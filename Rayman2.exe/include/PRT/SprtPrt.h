#ifndef D_THROW_PRT

#ifndef PRT_SPRTPRT_H
#define PRT_SPRTPRT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "cpa_expt.h"

#include "PRT/PrtSyst.h"
#include "PRT/PrtSrc.h"
#include "HDL/GmtHandl.h"
#include "MTH/MTH2D.h"

typedef struct PRT_tdstSpriteParticle_
{
	MTH_tdxReal			xDeathDate;
	MTH_tdxReal			xChangeSpriteDate;
	char				cNextSpriteIndex;
	MTH2D_tdstVector	stSize;
	char				a2_cRotateSpeed[2];
	unsigned char		a2_ucRotateAngle[2];
} PRT_tdstSpriteParticle;

typedef struct PRT_tdstSpriteData_
{
	ACP_tdxHandleOfSprite	hSprite;
	MTH_tdxReal				xTime;
	char					cProba;
	char					cNextSprite;
} PRT_tdstSpriteData;

typedef struct PRT_tdstSpriteCommonData_
{
	ACP_tdxIndex				xNumberOfSprites;

	PRT_tdstSpriteData			*d_stSpriteData;

	ACP_tdxHandleOfSprite		hSprite;
	GMT_tdxHandleToGameMaterial hMaterial;
}
  PRT_tdstSpriteCommonData;

extern CPA_EXPORT void PRT_fn_vSourceGenerateSpriteParticle
						(
							PRT_tdstParticlesSystem *_p_stParticlesSystem,
                            PRT_tdstParticlesSource *_p_stParticlesSource,
                            struct POS_tdstCompletePosition_ *_p_stSourceMatrix,
                            MTH_tdxReal _xTimeT
						);

#ifdef __cplusplus
};
#endif

#endif
#endif
