#include "AI/AI_types.h"
#include "AI/AI_Struc.h"
#include "AI/DsgVarTable.h"
#include "AI/DsgMem.h"

#define fn_ucGetDsgVar_128To127         fn_ucGetDsgVarBoolean
#define fn_ucGetDsgVarPositiveInteger   fn_ucGetDsgVarInteger
#define fn_ucSetDsgVar_128To127         fn_ucSetDsgVarBoolean
#define fn_ucSetDsgVar0To255            fn_ucSetDsgVarBoolean
#define fn_ucSetDsgVar0To65535          fn_ucSetDsgVar_32768To32767
#define fn_ucSetDsgVarPositiveInteger   fn_ucSetDsgVarInteger
#define fn_ucSetDsgVarAction            fn_ucSetDsgVarWayPoint
#define fn_ucSetDsgVarText              fn_ucSetDsgVarWayPoint
#define fn_ucSetDsgVarCaps              fn_ucSetDsgVarWayPoint
#define fn_ucSetDsgVarGraph             fn_ucSetDsgVarWayPoint
#define fn_ucSetDsgVarGameMaterial      fn_ucSetDsgVarComport
#define fn_ucSetDsgVarSuperObject       fn_ucSetDsgVarPerso

#include "AI/ProtVar.h"

/* 0x004A4278 */
tdstDsgVarTypeTableEntry a_stDsgVarTypeTable[eNbDsgVarType]=
{
			#define M_DEFINE_DSGVAR_TYPE(a,b,c,d,e,f,g,h,i,j) {d,g,h},
	#include "AI/DefVar.h"
	#undef M_DEFINE_DSGVAR_TYPE
};

/* 0x00481850 */
tdp_fn_ucGetDsgVarFunctionPtr fn_p_fn_pGetDsgVarGetFunctionPtr(enum tdeDsgVarTypeId_ eDsgVarTypeId)
{
	return(a_stDsgVarTypeTable[eDsgVarTypeId].p_fn_ucGetDsgVarFunction);
}

/* 0x00481860 */
tdp_fn_ucSetDsgVarFunctionPtr fn_p_fn_pGetDsgVarSetFunctionPtr(enum tdeDsgVarTypeId_ eDsgVarTypeId)
{
	return(a_stDsgVarTypeTable[eDsgVarTypeId].p_fn_ucSetDsgVarFunction);
}

/* 0x00481870 */
enum tdeVariableType_ fn_GetDsgVarType(enum tdeDsgVarTypeId_ eDsgVarTypeId)
{
   return(a_stDsgVarTypeTable[eDsgVarTypeId].eVariableType);
}
