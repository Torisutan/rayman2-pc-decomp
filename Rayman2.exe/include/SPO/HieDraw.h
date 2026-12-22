#ifndef RAYMAN2_SPO_HIEDRAW_H
#define RAYMAN2_SPO_HIEDRAW_H

#include "cpa_expt.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "SPO/HieHand.h"

/* 0x0045C210 */
extern CPA_EXPORT void HIE_fn_vSendStaticWorldToViewport(
	GLD_tdxHandleToViewportAttributes _hVpt,
	HIE_tdxHandleToSuperObject   _hSprObj,
	long _DrawMask,
	long _lCullingResult
);

extern CPA_EXPORT void HIE_fn_vSendCharacterToViewport(
	GLD_tdxHandleToViewportAttributes _hVpt,
	HIE_tdxHandleToSuperObject   _hSprObj,
	long _DrawMask,
	long _lCullingResult
);

/* 0x0045C850 */
extern CPA_EXPORT void HIE_fn_hFindAllMirrorsInHierarchy(
	GLD_tdxHandleToViewportAttributes _hVpt ,
	HIE_tdxHandleToSuperObject   _hSprObj,
	HIE_tdxHandleToSuperObject *p_hHandleOfMirror,
	ACP_tdxHandleOfObject	*p_hHandleOfGeometricMirror,
	short *p_shNbOfMirrors,
	short shNbMaxOfMirrors
);

/* 0x0045CC80 */
extern CPA_EXPORT ACP_tdxBool HIE_fn_bSendSPOToFixViewport ( struct GLD_tdstViewportAttributes_ *p_stFixViewportAttr, long _lDrawMask ) ;

/* 0x0045CD30 */
extern CPA_EXPORT struct GEO_tdstGeometricObject_ *HIE_fn_p_stGetGeometricObjectFromSuperObject( HIE_tdxHandleToSuperObject  h_SuperObject );

POS_tdstCompletePosition *HIE_hRetrieveCurrentMatrix(void);

/* 0x004315F0 */
ACP_tdxHandleToRadiosity ISI_hComputeBlendRLI(ACP_tdxHandleToRadiosity hRLI1, ACP_tdxHandleToRadiosity hRLI2, ACP_tdxIndex xNumISILOD, float xPercent);

#endif
