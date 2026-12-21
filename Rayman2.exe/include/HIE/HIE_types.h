#pragma once

#include <stddef.h>
#include "GLI/GLI_types.h"
#include "GEO/GEO_types.h"
#include "SPO/Specif/HieFunc.h"
#include "POS/POS_types.h"
#include "HIE/HIE_globals.h"
#include "LST/LstDef2.h"

#include "HIE/HieSpObj.h"

#include "SPO/HieMtStk.h"
#include "SPO/HieConst.h"

extern POS_tdstCompletePosition HIE_g_a_stCameraMatrixStack[HIE_C_lMaxMatrixInStack + 1];

extern void *HIE_g_a_hMatrixStack_backing[1 + HIE_C_lMaxMatrixInStack];

extern HIE_tdxHandleToSuperObject	gd_hFixSPO[HIE_C_MaxNumberOfSPOInTheFix] ;
extern HIE_tdxHandleToSuperObject	gd_hFixSPOSave[HIE_C_MaxNumberOfSPOInTheFix] ;
extern unsigned char gd_ucContextOfSPOSave[HIE_C_MaxNumberOfSPOInTheFix];

void HIE_fn_vIsolate(HIE_tdstSuperObject *_hSprObj);
void HIE_fn_vPseudoIsolate(HIE_tdstSuperObject *_hSprObj);
void HIE_fn_vPushMatrix(HIE_tdstSuperObject *hSprObj);
void HIE_fn_vRefreshHierarchy(HIE_tdstSuperObject *_hSprObj);
void HIE_fn_vPushOnCameraMatrixStack(HIE_tdstSuperObject *_hSprObj);
HIE_tdstSuperObject *HIE_fn_hForceGetSuperObjectNextBrother(HIE_tdstSuperObject *_hSprObj);
HIE_tdstSuperObject *HIE_fn_hForceGetSuperObjectPrevBrother(HIE_tdstSuperObject *_hSprObj);
HIE_tdstSuperObject *HIE_fn_p_stCreateSuperObjectTab(long _lSize);

void HIE_fn_vComputeNewRelativeMatrix(HIE_tdstSuperObject *_hSprObj);
void HIE_fn_vComputeNewRelativeScaleMatrix(HIE_tdstSuperObject *_hSprObj);
void HIE_fn_vChangeFather(HIE_tdstSuperObject *_hSprObj, HIE_tdstSuperObject *_hNewFather, unsigned char _bFirstChild);

void HIE_fn_vInitGlobalMatrixFrameCounter(long lValue);
void HIE_fn_vInvalidateAllGlobalMatrices(void);
void HIE_fn_vInvalidateOneGlobalMatrix(HIE_tdstSuperObject *_hSprObj);
void HIE_fn_vInvalidateHierarchy(HIE_tdstSuperObject *_hSprObj);

POS_tdstCompletePosition *HIE_hRetrieveCurrentMatrix(void);

HIE_tdstSuperObject *HIE_fn_hCreateSuperObject(void);
void HIE_fn_vDestroySuperObject(HIE_tdstSuperObject *hOldSuperObject);

#include "SPO/HiePick.h"
