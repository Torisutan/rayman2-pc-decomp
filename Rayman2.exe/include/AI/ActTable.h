#if !defined(__ACTTABLE_H__)
#define __ACTTABLE_H__

#include "cpa_expt.h"

struct AI_tdstIntelligence_;
struct tdstNodeInterpret_;

/* 0x004826E0 */
unsigned char fn_ucIsRuleAndNodeInActionTable(struct AI_tdstIntelligence_ *p_stIntelligence,unsigned char ucNumRule,struct tdstNodeInterpret_ *p_stNode);
unsigned char fn_ucFindPlaceInActionTable(struct AI_tdstIntelligence_ *p_stIntelligence);

void fn_vUseCurrentActionTableEntry(struct AI_tdstIntelligence_ *p_stIntelligence,unsigned char ucNRule,struct tdstNodeInterpret_ *p_stNode);

#undef extern
#define EXTERN_AI_DLL extern

EXTERN_AI_DLL CPA_EXPORT void fn_vInitActionTable(struct AI_tdstIntelligence_ *p_stIntelligence);

#undef EXTERN_AI_DLL

#endif
