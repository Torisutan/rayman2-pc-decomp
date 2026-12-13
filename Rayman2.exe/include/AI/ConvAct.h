#if !defined(__CONV_ACT_H__)
#define __CONV_ACT_H__

#include "cpa_expt.h"
#include "AI/TypePtr.h"

#undef extern
#define EXTERN_AI_DLL extern

enum tdeMetaActionId_;

EXTERN_AI_DLL CPA_EXPORT char *szGetMetaActionTypeInParamFromId(enum tdeMetaActionId_ eMetaActionId);

tdp_fn_p_stMetaActionInitFunctionPtr fn_p_fn_pGetMetaActionInitFunctionPtr(enum tdeMetaActionId_ eMetaActionId);
tdp_fn_ucMetaActionFunctionPtr fn_p_fn_pGetMetaActionFunctionPtr(enum tdeMetaActionId_ eMetaActionId);

#undef EXTERN_AI_DLL

#endif
