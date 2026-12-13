#include "AI/AI_types.h"
#include "AI/EnumOper.h"
#include "AI/ProtOper.h"

typedef struct tdstOperatorEntry_
{

    AI_tdp_fn_p_stOperatorFunctionPtr p_fn_p_stOperatorFunction;
} tdstOperatorEntry;

tdstOperatorEntry a_stOperatorTable[eNbOperator]
=
{

		#define M_DEFINE_OPERATOR(a,b,c,d,e,f) { d },
	#include "AI/DefOper.h"
	#undef M_DEFINE_OPERATOR
}
;

AI_tdp_fn_p_stOperatorFunctionPtr fn_p_fn_pGetOperatorFunctionPtr(enum tdeOperatorId_ eOperatorId)
{
  return(a_stOperatorTable[eOperatorId].p_fn_p_stOperatorFunction);
}
