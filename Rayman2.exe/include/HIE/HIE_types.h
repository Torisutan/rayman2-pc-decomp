#pragma once

#include <stddef.h>
#include "GLI/GLI_types.h"
#include "GEO/GEO_types.h"
#include "SPO/SPO_types.h"
#include "POS/POS_types.h"
#include "HIE/HIE_globals.h"
#include "LST/LstDef2.h"

#include "HIE/HieSpObj.h"

#define HIE_g_p_stCurrentInCamCoordsMatrix g_p_stCurrentInCamCoordsMatrix

#include "SPO/HieMtStk.h"
#include "SPO/HieConst.h"

extern POS_tdstCompletePosition HIE_g_a_stCameraMatrixStack[HIE_C_lMaxMatrixInStack + 1];

extern void *HIE_g_a_hMatrixStack_backing[1 + HIE_C_lMaxMatrixInStack];

extern HIE_tdstSuperObject *HIE_gd_hFixSPO[HIE_C_MaxNumberOfSPOInTheFix];
extern HIE_tdstSuperObject *HIE_gd_hFixSPOSave[HIE_C_MaxNumberOfSPOInTheFix];
extern unsigned char HIE_gd_ucContextOfSPOSave[HIE_C_MaxNumberOfSPOInTheFix];

static __inline void *HIE_fn_hGetSuperObjectObject(HIE_tdstSuperObject *_hSprObj)
{
    return _hSprObj->hLinkedObject.p_Void;
}

static __inline POS_tdstCompletePosition *HIE_fn_hGetSuperObjectMatrix(HIE_tdstSuperObject *_hSprObj)
{
    return (POS_tdstCompletePosition *)_hSprObj->hLocalMatrix;
}
static __inline POS_tdstCompletePosition *HIE_fn_hGetSuperObjectGlobalMatrix(HIE_tdstSuperObject *_hSprObj)
{
    return (POS_tdstCompletePosition *)_hSprObj->hGlobalMatrix;
}

static __inline void HIE_fn_vValidateGlobalMatrix(HIE_tdstSuperObject *_hSprObj)
{
    _hSprObj->lLastComputeFrame = HIE_gs_lCurrentFrame;
}

static __inline MTH_tdxReal HIE_fn_fGetSuperObjectTransparenceLevel(HIE_tdstSuperObject *_hSprObj)
{
    return _hSprObj->fTransparenceLevel;
}
static __inline void HIE_fn_vSetSuperObjectTransparenceLevel(HIE_tdstSuperObject *_hSprObj, MTH_tdxReal _fLevel)
{
    _hSprObj->fTransparenceLevel = _fLevel;
}
static __inline long HIE_fn_lGetSuperObjectDrawMask(HIE_tdstSuperObject *_hSprObj)
{
    return _hSprObj->lDrawModeMask;
}
static __inline void HIE_fn_vSetSuperObjectDrawMask(HIE_tdstSuperObject *_hSprObj, long _lDrawMask)
{
    _hSprObj->lDrawModeMask = _lDrawMask;
}
static __inline unsigned long HIE_fn_SO_ulGetFlags(HIE_tdstSuperObject *_hSprObj)
{
    return _hSprObj->ulFlags;
}
static __inline void HIE_fn_vSetSuperObjectBoundingVolume(HIE_tdstSuperObject *_hSprObj, void *_hBoundingVolume)
{
    _hSprObj->hBoundingVolume = _hBoundingVolume;
}
static __inline void HIE_fn_SO_vSetFlags(HIE_tdstSuperObject *_hSprObj, unsigned long _ulFlags)
{
    _hSprObj->ulFlags = _ulFlags;
}

static __inline HIE_tdstSuperObject *HIE_fn_hGetElementFromSuperObjectTab(HIE_tdstSuperObject *_p_stTab, long _lIndex)
{
    return &_p_stTab[_lIndex];
}
static __inline long HIE_fn_hGetIndexFromSuperObjectTabAndElement(HIE_tdstSuperObject *_p_stTab, HIE_tdstSuperObject *_hSprObj)
{
    return (long)(_hSprObj - _p_stTab);
}

void HIE_fn_vSetSuperObjectExcluLight(HIE_tdstSuperObject *_hSprObj, unsigned char _bExcluLight);

void HIE_fn_vIsolate(HIE_tdstSuperObject *_hSprObj);
void HIE_fn_vPseudoIsolate(HIE_tdstSuperObject *_hSprObj);
void HIE_fn_vSetSuperObjectObjectAndType(HIE_tdstSuperObject *_hSprObj, void *_hObj, unsigned long _ulType);
void HIE_fn_vInitMatrixStack(void);
ACP_tdxBool HIE_fn_bStoreMatrix(void *hMatrix);
ACP_tdxBool HIE_fn_bPopMatrix(void);
void HIE_fn_vPushMatrix(HIE_tdstSuperObject *hSprObj);
void HIE_fn_vRefreshHierarchy(HIE_tdstSuperObject *_hSprObj);
void HIE_fn_vPushOnCameraMatrixStack(HIE_tdstSuperObject *_hSprObj);
HIE_tdstSuperObject *HIE_fn_hForceGetSuperObjectNextBrother(HIE_tdstSuperObject *_hSprObj);
HIE_tdstSuperObject *HIE_fn_hForceGetSuperObjectPrevBrother(HIE_tdstSuperObject *_hSprObj);
HIE_tdstSuperObject *HIE_fn_p_stCreateSuperObjectTab(long _lSize);
HIE_tdstSuperObject *HIE_fn_hGetElementFormFixViewport(short xIndex);

void HIE_fn_vComputeNewRelativeMatrix(HIE_tdstSuperObject *_hSprObj);
void HIE_fn_vComputeNewRelativeScaleMatrix(HIE_tdstSuperObject *_hSprObj);
void HIE_fn_vChangeFather(HIE_tdstSuperObject *_hSprObj, HIE_tdstSuperObject *_hNewFather, unsigned char _bFirstChild);

void HIE_fn_vInitGlobalMatrixFrameCounter(long lValue);
void HIE_fn_vInvalidateAllGlobalMatrices(void);
void HIE_fn_vInvalidateOneGlobalMatrix(HIE_tdstSuperObject *_hSprObj);
void HIE_fn_vInvalidateHierarchy(HIE_tdstSuperObject *_hSprObj);
void HIE_fn_SO_vSetSuperimposedFlag(HIE_tdstSuperObject *_hSO);
void HIE_fn_SO_vClearSuperimposedFlag(HIE_tdstSuperObject *_hSO);
void HIE_fn_SO_SwitchSuperImposedTab(long lParam);

void HIE_fn_vSetMagnetModification(HIE_tdstSuperObject *_hSprObj, unsigned char _xModified);
unsigned char HIE_fn_bGetMagnetModification(HIE_tdstSuperObject *_hSprObj);

ACP_tdxBool HIE_fn_bSendSPOToFixViewport(void *_hVpt, long _lDrawMask);
void HIE_fn_vSendStaticWorldToViewport(void *hVpt, HIE_tdstSuperObject *hSprObj, long DrawMask, long lCullingResult);
void HIE_fn_vSendCharacterModulesToViewPort(void *hVpt, HIE_tdstSuperObject *hSprObj, long DrawMask);
void HIE_fn_vSendCharacterToViewport(void *hVpt, HIE_tdstSuperObject *hSprObj, long DrawMask, long lCullingResult);

POS_tdstCompletePosition *HIE_hRetrieveCurrentMatrix(void);

ACP_tdxBool HIE_fn_bLoadIdentity(void);

void HIE_fn_hFindAllMirrorsInHierarchy(void *hVpt, HIE_tdstSuperObject *hSprObj,
    HIE_tdstSuperObject **p_hHandleOfMirror, void **p_hHandleOfGeometricMirror,
    short *p_shNbOfMirrors, short shNbMaxOfMirrors);

void *HIE_fn_p_stGetGeometricObjectFromSuperObject(HIE_tdstSuperObject *h_SuperObject);

void SPO_ReinitSuperimposedArray(void);
HIE_tdstSuperObject *HIE_fn_hCreateSuperObject(void);
void HIE_fn_vDestroySuperObject(HIE_tdstSuperObject *hOldSuperObject);
void *GEO_fn_hCreateMatrix(void);
void HIE_fn_vCreateMatrixStack(void);

#include "SPO/HiePick.h"
