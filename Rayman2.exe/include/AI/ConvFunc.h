#if !defined(__CONV_FUNC_H__)
#define __CONV_FUNC_H__

#include "cpa_expt.h"
#include "AI/TypePtr.h"

#undef extern
#define EXTERN_AI_DLL extern

enum tdeFuncId_;

EXTERN_AI_DLL CPA_EXPORT unsigned char fn_ucGetFunctionUltraOperator(enum tdeFuncId_ eFuncId);

	tdp_fn_p_stFunctionFunctionPtr fn_p_fn_pGetFunctionFunctionPtr(enum tdeFuncId_ eFuncId);

#undef EXTERN_AI_DLL

#endif
