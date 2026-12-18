#ifndef RAYMAN2_HIE_HIESPOBJ_H
#define RAYMAN2_HIE_HIESPOBJ_H

#include "cpa_expt.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"
#include "POS/POS_types.h"
#include "LST/LstDef2.h"
#include "SPO/HieHand.h"
#include "SPO/HieDef.h"
#include "SPO/HieConst.h"

extern ACP_tdxIndex	g_xFixIndex;

typedef union HIE_tduLinkedObject_
{
	struct HIE_tdstSuperObject_					* p_stSuperObject;
	struct GEO_tdstGeometricObject_				* p_stGeometricObject;
	struct PO_tdstPhysicalObject_				* p_stPhysicalObject;
	struct IPO_tdstInstanciatedPhysicalObject_	* p_stInstanciatedPhysicalObject;
	struct SECT_tdstSector_						* p_stSector;
	struct tdstEngineObject_					* p_stCharacter;
	struct GLI_tdstLight_						* p_stLight;
	void* p_Void;
} HIE_tduLinkedObject;

typedef struct HIE_tdstSuperObject_
{

	unsigned long 								ulTypeOfLinkedObject;

	HIE_tduLinkedObject							hLinkedObject;
	LST2_M_DynamicParentDeclaration(struct HIE_tdstSuperObject_*)
	LST2_M_DynamicChildDeclaration(struct HIE_tdstSuperObject_*, struct HIE_tdstSuperObject_*)
	GEO_tdxHandleToMatrix						hLocalMatrix;
	GEO_tdxHandleToMatrix						hGlobalMatrix;
	long										lLastComputeFrame;
	long										lDrawModeMask;
	unsigned long								ulFlags;

	void *										hBoundingVolume;

	MTH_tdxReal									fTransparenceLevel;

#if !defined(U64) && !defined(NITRO)
	MTH3D_tdstVector							stSemiLookAtVector ;
#endif

#ifdef ACTIVE_EDITOR
	long										llastComputeFrameForModule;
#endif

} HIE_tdstSuperObject;

#undef __HIE_EXTERN
#ifdef __HIE_GLOBALS
#define __HIE_EXTERN
#else
#define __HIE_EXTERN extern
#endif

__HIE_EXTERN long HIE_gs_lCurrentFrame ;

static __inline struct HIE_tdstSuperObject_ *HIE_fn_hGetSuperObjectFather(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_hGetSuperObjectFather(_hSprObj);
}

static __inline struct HIE_tdstSuperObject_ *HIE_fn_hGetSuperObjectNextBrother(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_hNextChild(_hSprObj);
}

static __inline struct HIE_tdstSuperObject_ *HIE_fn_hGetSuperObjectFirstChild(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_hFirstChild(_hSprObj);
}

static __inline void HIE_fn_vSuperObjectAddTail(struct HIE_tdstSuperObject_ *_hNewFather, struct HIE_tdstSuperObject_ *_hSprObj)
{
	HIE_M_vAddTail(_hNewFather, _hSprObj);
}

static __inline void HIE_fn_vSuperObjectAddHead(struct HIE_tdstSuperObject_ *_hNewFather, struct HIE_tdstSuperObject_ *_hSprObj)
{
	HIE_M_vAddHead(_hNewFather, _hSprObj);
}

static __inline unsigned long HIE_fn_ulGetSuperObjectType(struct HIE_tdstSuperObject_ *_hSprObj)
{
    return HIE_M_xGetSuperObjectMember(_hSprObj,ulTypeOfLinkedObject);
}

static __inline HIE_tdxHandleToVoid HIE_fn_hGetSuperObjectObject(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hLinkedObject.p_Void);
}

static __inline GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectGlobalMatrix(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hGlobalMatrix);
}

static __inline GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectMatrix(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hLocalMatrix);
}

static __inline ACP_tdxBool HIE_fn_SO_bIsSuperimposed(struct HIE_tdstSuperObject_ *_hSO)
{
    return (ACP_tdxBool)(_hSO->ulFlags & HIE_C_Flag_ulSuperimposed);
}

static __inline ACP_tdxBool HIE_fn_SO_bIsNotPickable(struct HIE_tdstSuperObject_ *_hSO)
{
    return (ACP_tdxBool)(_hSO->ulFlags & HIE_C_Flag_ulNotPickable);
}

static __inline ACP_tdxBool HIE_fn_SO_bIsHidden(struct HIE_tdstSuperObject_ *_hSO)
{
    return (ACP_tdxBool)(_hSO->ulFlags & HIE_C_Flag_ulHidden);
}

static __inline ACP_tdxBool HIE_fn_SO_bCheckChildren (struct HIE_tdstSuperObject_ *_hSO)
{
	return (ACP_tdxBool)((_hSO->ulFlags & HIE_C_Flag_ulCheckChildren) >> 8);
}

static __inline ACP_tdxBool HIE_fn_SO_bHasABoxBoundingVolume(struct HIE_tdstSuperObject_ *_hSO)
{
	return (ACP_tdxBool)(_hSO->ulFlags & HIE_C_Flag_ulTypeOfBoundingVolume);
}

static __inline ACP_tdxBool HIE_fn_SO_bHasNoTransformationMatrix(struct HIE_tdstSuperObject_ *_hSO)
{
	return (ACP_tdxBool) (_hSO->ulFlags & HIE_C_Flag_ulNoTransformationMatrix);
}

static __inline void * HIE_fn_hGetSuperObjectBoundingVolume(struct HIE_tdstSuperObject_ *_hSprObj)
{
		return (HIE_M_xGetSuperObjectMember(_hSprObj, hBoundingVolume));
}

static __inline unsigned char HIE_fn_bGetSuperObjectExcluLight(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return (unsigned char)((_hSprObj->ulFlags & HIE_C_Flag_ExcluLight) >> 16);
}

#include "SPO/HieMacro.h"

#endif

#include "HIE/HIE_types.h"
