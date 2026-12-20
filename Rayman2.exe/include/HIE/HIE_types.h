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
void HIE_fn_vInitMatrixStack(void);
ACP_tdxBool HIE_fn_bStoreMatrix(void *hMatrix);
ACP_tdxBool HIE_fn_bPopMatrix(void);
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

ACP_tdxBool HIE_fn_bSendSPOToFixViewport(void *_hVpt, long _lDrawMask);
void HIE_fn_vSendStaticWorldToViewport(void *hVpt, HIE_tdstSuperObject *hSprObj, long DrawMask, long lCullingResult);
void HIE_fn_vSendCharacterModulesToViewPort(void *hVpt, HIE_tdstSuperObject *hSprObj, long DrawMask);
void HIE_fn_vSendCharacterToViewport(void *hVpt, HIE_tdstSuperObject *hSprObj, long DrawMask, long lCullingResult);

POS_tdstCompletePosition *HIE_hRetrieveCurrentMatrix(void);

ACP_tdxBool HIE_fn_bLoadIdentity(void);

void HIE_fn_hFindAllMirrorsInHierarchy(void *hVpt, HIE_tdstSuperObject *hSprObj,
    HIE_tdstSuperObject **p_hHandleOfMirror, ACP_tdxHandleOfObject *p_hHandleOfGeometricMirror,
    short *p_shNbOfMirrors, short shNbMaxOfMirrors);

void *HIE_fn_p_stGetGeometricObjectFromSuperObject(HIE_tdstSuperObject *h_SuperObject);

HIE_tdstSuperObject *HIE_fn_hCreateSuperObject(void);
void HIE_fn_vDestroySuperObject(HIE_tdstSuperObject *hOldSuperObject);
void *GEO_fn_hCreateMatrix(void);
void HIE_fn_vCreateMatrixStack(void);

#include "SPO/HiePick.h"
