#if !defined(__CONV_PROC_H__)
#define __CONV_PROC_H__

#include "cpa_expt.h"
#include "AI/TypePtr.h"

#undef extern
#define EXTERN_AI_DLL extern

enum tdeProcedureId_;

EXTERN_AI_DLL CPA_EXPORT unsigned char fn_ucGetProcedureUltraOperator(enum tdeProcedureId_ eProcId);

	tdp_fn_p_stProcedureFunctionPtr fn_p_fn_pGetProcedureFunctionPtr(enum tdeProcedureId_ eProcedureId);

#undef EXTERN_AI_DLL

#endif
