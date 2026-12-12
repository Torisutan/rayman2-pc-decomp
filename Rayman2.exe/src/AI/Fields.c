#include <string.h>
#include "MTH/MTH_flt.h"
#include "AI/AI_types.h"
#include "AI/AI_Struc.h"
#include "GAM/PlayAnim.h"
#include "AI/FieldTable.h"
#include "AI/Getset.h"
#include "POS/POS_types.h"

#include "AI/AITools.h"

void __cdecl fn_vSetFieldTypeVector(AI_tdstGetSetParam *p_stValue)
{
    (void)p_stValue;
}

void __cdecl fn_vGetFieldTypeComport(AI_tdstGetSetParam *p_stValue)
{
    (void)p_stValue;
}

void __cdecl fn_vSetFieldTypeComport(AI_tdstGetSetParam *p_stValue)
{
    (void)p_stValue;
}

#include "DNM/DNM.h"

#include "MTH/MTH3D.h"

#include "AI/ProtFild.h"

/* 0x004A6598 */
tdstFieldTableEntryA a_stFieldTableA[18] =
{
    { 2, fn_ucGetFieldPosition,          fn_ucSetFieldDefaultFunction },
    { 2, fn_ucGetFieldOrientation,       fn_ucSetFieldDefaultFunction },
    { 2, fn_ucGetFieldSpeed,             fn_ucSetFieldDefaultFunction },
    { 1, fn_ucGetFieldNormSpeed,         fn_ucSetFieldDefaultFunction },
    { 2, fn_ucGetFieldAbsoluteAxisX,     fn_ucSetFieldDefaultFunction },
    { 2, fn_ucGetFieldAbsoluteAxisX,     fn_ucSetFieldDefaultFunction },
    { 2, fn_ucGetFieldAbsoluteAxisX,     fn_ucSetFieldDefaultFunction },
    { 3, fn_ucGetFieldPrevComportIntell, fn_ucSetFieldDefaultFunction },
    { 3, fn_ucGetFieldPrevComportReflex, fn_ucSetFieldDefaultFunction },
    { 1, fn_ucGetFieldShadowScaleX,      fn_ucSetFieldShadowScaleX },
    { 1, fn_ucGetFieldShadowScaleY,      fn_ucSetFieldShadowScaleY },
    { 2, IPT_PC_fn_ucGetFieldPadGlobalVector,    IPT_PC_fn_ucSetFieldPadGlobalVector },
    { 0, IPT_PC_fn_ucGetFieldPadHorizontalAxis,  IPT_PC_fn_ucSetFieldPadHorizontalAxis },
    { 0, IPT_PC_fn_ucGetFieldPadVerticalAxis,    IPT_PC_fn_ucSetFieldPadVerticalAxis },
    { 1, IPT_PC_fn_ucGetFieldPadAnalogForce,     IPT_PC_fn_ucSetFieldPadAnalogForce },
    { 1, IPT_PC_fn_ucGetFieldPadTrueAnalogForce, IPT_PC_fn_ucSetFieldPadTrueAnalogForce },
    { 1, IPT_PC_fn_ucGetFieldPadRotationAngle,   IPT_PC_fn_ucSetFieldPadRotationAngle },
    { 0, IPT_PC_fn_ucGetFieldPadSector,          IPT_PC_fn_ucSetFieldPadSector },
};

/* 0x004A6670 */
tdstFieldTableEntryB a_stFieldTypeTable[5] =
{
    { 6,    fn_vGetFieldTypeInteger, fn_vSetFieldTypeInteger },
    { 8,    fn_vGetFieldTypeFloat,   fn_vGetFieldTypeFloat   },
    { 0x15, fn_vGetFieldTypeVector,  fn_vSetFieldTypeVector  },
    { 0x22, fn_vGetFieldTypeComport, fn_vSetFieldTypeComport },
    { 3,    fn_vGetFieldTypeInteger, fn_vSetFieldTypeInteger },
};

void __cdecl fn_vGetFieldTypeVector(AI_tdstGetSetParam *p_stValue)
{
    (void)p_stValue;
}

/* 0x00455060 */
unsigned char __cdecl fn_ucSetFieldDefaultFunction(HIE_tdxHandleToSuperObject hSuperObjPerso,
                                                   AI_tdstGetSetParam *p_stGetSetParam)
{
    return 0;
}

/* 0x00487C60 */
void __cdecl fn_vSetFieldTypeInteger(AI_tdstGetSetParam *p_stValue)
{
    (void)fn_ucIsThereFloatIfYesConvertItToInteger(p_stValue);
}

/* 0x00487C70 */
unsigned char fn_ucSetFieldValue(enum tdeFieldId_ eFieldId, HIE_tdstSuperObject *hSuperObjPerso, struct tdstGetSetParam_ *p_stGetSetParam)
{
    unsigned long         eFieldType                 = fn_eGetFieldTypeIndex(eFieldId);
    tdp_fn_ucGetSetField  p_fn_cSetFieldFunction     = fn_p_fn_ucGetFieldSetFunctionPtr(eFieldId);
    tdp_fn_vFieldPostProc p_fn_vSetFieldTypeFunction = fn_p_fn_vSetFieldPostProcFunctionPtr(eFieldType);

    p_fn_vSetFieldTypeFunction(p_stGetSetParam);

    return(p_fn_cSetFieldFunction(hSuperObjPerso,p_stGetSetParam));
}

/* 0x00487CB0 */
void __cdecl fn_vGetFieldTypeFloat(AI_tdstGetSetParam *p_stGetSetParam)
{
  if (!M_IsFloatType(p_stGetSetParam))
  {
	M_Full_GetSetParam_Float(p_stGetSetParam,MTH_M_xLongToReal(M_GetSetParam_lValue(p_stGetSetParam)));
  }
}

/* 0x00487CD0 */
void __cdecl fn_vGetFieldTypeInteger(AI_tdstGetSetParam *p_stGetSetParam)
{
  if (M_IsFloatType(p_stGetSetParam))
  {
	M_Full_GetSetParam_Integer(p_stGetSetParam,MTH_M_xRealToLong(M_GetSetParam_xValue(p_stGetSetParam)));
  }
}

/* 0x00487CF0 */
unsigned char fn_ucGetFieldValue(enum tdeFieldId_ eFieldId, HIE_tdstSuperObject *hSuperObjPerso, struct tdstGetSetParam_ *p_stGetSetParam)
{
    unsigned long         eFieldType                 = fn_eGetFieldTypeIndex(eFieldId);
    tdp_fn_ucGetSetField  p_fn_cGetFieldFunction     = fn_p_fn_ucGetFieldGetFunctionPtr(eFieldId);
    tdp_fn_vFieldPostProc p_fn_vGetFieldTypeFunction = fn_p_fn_vGetFieldPostProcFunctionPtr(eFieldType);
    char                  ret                        = C_INVALID_SET;

    M_GetSetParam_Clear(p_stGetSetParam);

    ret = p_fn_cGetFieldFunction(hSuperObjPerso,p_stGetSetParam);

    if (ret == C_VALID_GET)
    {

        p_fn_vGetFieldTypeFunction(p_stGetSetParam);
    }
    return(ret);
}

/* 0x00488FA0 */
tdp_fn_vFieldPostProc __cdecl fn_p_fn_vGetFieldPostProcFunctionPtr(unsigned long ulTypeIndex)
{
    return a_stFieldTypeTable[ulTypeIndex].p_fn_vGetPostProc;
}

/* 0x00488FB0 */
tdp_fn_vFieldPostProc __cdecl fn_p_fn_vSetFieldPostProcFunctionPtr(unsigned long ulTypeIndex)
{
    return a_stFieldTypeTable[ulTypeIndex].p_fn_vSetPostProc;
}

/* 0x00488FC0 */
unsigned long __cdecl fn_eGetFieldTypeIndex(unsigned long ulFieldId)
{
    return a_stFieldTableA[ulFieldId].eTypeIndex;
}

/* 0x00488FD0 */
tdp_fn_ucGetSetField __cdecl fn_p_fn_ucGetFieldGetFunctionPtr(unsigned long ulFieldId)
{
    return a_stFieldTableA[ulFieldId].p_fn_ucGetField;
}

/* 0x00488FE0 */
tdp_fn_ucGetSetField __cdecl fn_p_fn_ucGetFieldSetFunctionPtr(unsigned long ulFieldId)
{
    return a_stFieldTableA[ulFieldId].p_fn_ucSetField;
}

/* 0x0048CE20 */
unsigned char __cdecl fn_ucGetFieldPrevComportIntell(HIE_tdxHandleToSuperObject hSuperObjPerso,
                                                     AI_tdstGetSetParam *p_stGetSetParam)
{
    AI_tdstComport *p_stComport;

    p_stComport = AI_M_GetPrevComport(AI_M_p_stGetIntelligence(M_pstGetMindOfBrain(M_GetMSHandle(hSuperObjPerso, Brain))));
    M_Full_GetSetParam_pComport(p_stGetSetParam, p_stComport);
    return(C_VALID_GET);
}

/* 0x0048CE50 */
unsigned char __cdecl fn_ucGetFieldPrevComportReflex(HIE_tdxHandleToSuperObject hSuperObjPerso,
                                                     AI_tdstGetSetParam *p_stGetSetParam)
{
    AI_tdstComport *p_stComport;

    p_stComport = AI_M_GetPrevComport(AI_M_p_stGetReflex(M_pstGetMindOfBrain(M_GetMSHandle(hSuperObjPerso, Brain))));
    M_Full_GetSetParam_pComport(p_stGetSetParam, p_stComport);
    return(C_VALID_GET);
}

/* 0x0048CE80 */
static __inline MTH_tdxReal fn_x3dDataGetShadowScaleXFromSO(HIE_tdstSuperObject *_hSO)
{
	return M_GetMSHandle(_hSO,3dData)->xShadowScaleX;
}

static __inline void fn_v3dDataSetShadowScaleXInSO(HIE_tdstSuperObject *_hSO, MTH_tdxReal _xScaleX)
{
	M_GetMSHandle(_hSO,3dData)->xShadowScaleX=_xScaleX;
}

static __inline MTH_tdxReal fn_x3dDataGetShadowScaleYFromSO(HIE_tdstSuperObject *_hSO)
{
	return M_GetMSHandle(_hSO,3dData)->xShadowScaleY;
}

static __inline void fn_v3dDataSetShadowScaleYInSO(HIE_tdstSuperObject *_hSO, MTH_tdxReal _xScaleY)
{
	M_GetMSHandle(_hSO,3dData)->xShadowScaleY=_xScaleY;
}

/* 0x0048CE80 */
unsigned char fn_ucGetFieldShadowScaleX(HIE_tdstSuperObject *hSuperObjPerso, AI_tdstGetSetParam *p_stGetSetParam)
{
	M_Full_GetSetParam_Float(p_stGetSetParam, fn_x3dDataGetShadowScaleXFromSO(hSuperObjPerso));

    return(C_VALID_GET);
}

/* 0x0048CEA0 */
unsigned char fn_ucSetFieldShadowScaleX(HIE_tdstSuperObject *hSuperObjPerso, AI_tdstGetSetParam *p_stGetSetParam)
{
	fn_v3dDataSetShadowScaleXInSO(hSuperObjPerso, M_GetSetParam_xValue(p_stGetSetParam));

    return(C_VALID_SET);
}

/* 0x0048CEC0 */
unsigned char fn_ucGetFieldShadowScaleY(HIE_tdstSuperObject *hSuperObjPerso, AI_tdstGetSetParam *p_stGetSetParam)
{
	M_Full_GetSetParam_Float(p_stGetSetParam, fn_x3dDataGetShadowScaleYFromSO(hSuperObjPerso));

    return(C_VALID_GET);
}

/* 0x0048CEE0 */
unsigned char fn_ucSetFieldShadowScaleY(HIE_tdstSuperObject *hSuperObjPerso, AI_tdstGetSetParam *p_stGetSetParam)
{
	fn_v3dDataSetShadowScaleYInSO(hSuperObjPerso, M_GetSetParam_xValue(p_stGetSetParam));

    return(C_VALID_SET);
}

/* 0x0048CF00 */
unsigned char __cdecl fn_ucGetFieldPosition(HIE_tdstSuperObject *hSuperObjPerso,
                                            AI_tdstGetSetParam *p_stGetSetParam)
{

	M_Full_GetSetParam_p_stVertex(p_stGetSetParam,POS_fn_vGetTranslationVectorReadOnly(hSuperObjPerso->hGlobalMatrix));
	return(C_VALID_GET);
}
unsigned char __cdecl fn_ucGetFieldOrientation(HIE_tdstSuperObject *hSuperObjPerso, AI_tdstGetSetParam *p_stGetSetParam)
{

	MTH3D_tdstVector stVertexDirection, stVertex;

	MTH3D_M_vSetVectorElements(&stVertexDirection, MTH_C_ZERO, MTH_C_MinusONE, MTH_C_ZERO);
	POS_fn_vMulMatrixVertex(&stVertexDirection,HIE_fn_hGetSuperObjectGlobalMatrix(hSuperObjPerso),&stVertexDirection);

	POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hSuperObjPerso),&stVertex);

	MTH3D_M_vSubVector(&stVertexDirection, &stVertexDirection, &stVertex);
	MTH3D_M_vNormalizeVector(&stVertexDirection,&stVertexDirection);

	M_Full_GetSetParam_p_stVertex(p_stGetSetParam,&stVertexDirection);
    return(C_VALID_GET);
}

/* 0x0048D000 */
unsigned char __cdecl fn_ucGetFieldSpeed(HIE_tdstSuperObject *hSuperObjPerso,
                                         AI_tdstGetSetParam *p_stGetSetParam)
{
	MS_tdxHandleToDynam h_Dynam;

	MTH3D_tdstVector *p_stDest = &(M_GetSetParam_stVertexValue(p_stGetSetParam));
	h_Dynam = M_GetMSHandle(hSuperObjPerso,Dynam);

	M_GetSetParam_Type(p_stGetSetParam) = E_vt_Vector;
	if ( h_Dynam )
	{
		DNM_tdstDynamics *p_stDynamic;
		p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
		if ( p_stDynamic )
		{
			*p_stDest = *DNM_M_pDynamicsGetPreviousSpeed (p_stDynamic);
			return(C_VALID_GET);
		}
	}
	MTH3D_M_vNullVector(p_stDest);
	return(C_VALID_GET);
}

/* 0x0048D060 */
unsigned char __cdecl fn_ucGetFieldNormSpeed(HIE_tdstSuperObject *hSuperObjPerso,
                                             AI_tdstGetSetParam *p_stGetSetParam)
{
	MS_tdxHandleToDynam h_Dynam;

	h_Dynam = M_GetMSHandle(hSuperObjPerso,Dynam);

	M_GetSetParam_Type(p_stGetSetParam) = E_vt_Float;

	if (h_Dynam!=NULL)
	{
		DNM_tdstDynamics* pstDynamic;
		pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
		if ( pstDynamic )
		{
			MTH3D_tdstVector *p_stCurrSpeed = DNM_M_pDynamicsGetPreviousSpeed (pstDynamic);
			M_GetSetParam_xValue(p_stGetSetParam) = MTH3D_M_xNormVector(p_stCurrSpeed);
			return(C_VALID_GET);
		}
	}

	M_GetSetParam_xValue(p_stGetSetParam) = MTH_C_ZERO;
	return(C_VALID_GET);
}

/* 0x0048D0D0 */
unsigned char __cdecl fn_ucGetFieldAbsoluteAxisX(HIE_tdstSuperObject *hSuperObjPerso,
                                                 AI_tdstGetSetParam *p_stGetSetParam)
{
	POS_tdstCompletePosition *p_stAbsolutePosition = NULL;
	MTH3D_tdstVector *p_stI = NULL,*p_stJ = NULL,*p_stK = NULL;

	p_stAbsolutePosition  =  HIE_fn_hGetSuperObjectGlobalMatrix(hSuperObjPerso);
	POS_fn_vGetRotationMatrix(p_stAbsolutePosition ,p_stI,p_stJ,p_stK);
	M_Full_GetSetParam_p_stVertex(p_stGetSetParam,p_stI);

    return(C_VALID_GET);
}
