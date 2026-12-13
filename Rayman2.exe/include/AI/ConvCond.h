#if !defined(__CONV_COND_H__)
#define __CONV_COND_H__

#include "cpa_expt.h"
#include "AI/TypePtr.h"

#undef extern
#define EXTERN_AI_DLL extern

enum tdeCondId_;

EXTERN_AI_DLL CPA_EXPORT unsigned char fn_ucGetConditionUltraOperator(enum tdeCondId_ eCondId);

	tdp_fn_p_stConditionFunctionPtr fn_p_fn_pGetConditionFunctionPtr(enum tdeCondId_ eCondId);

#undef EXTERN_AI_DLL

#endif
