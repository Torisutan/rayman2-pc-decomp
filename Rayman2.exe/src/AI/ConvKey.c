#include "AI/AI_types.h"
#include "AI/EnumKey.h"
#include "AI/ProtKey.h"

typedef struct tdstKeyWordEntry_
{

    AI_tdp_fn_p_stKeyWordFunctionPtr p_fn_p_stKeyWordFunction;
} tdstKeyWordEntry;

tdstKeyWordEntry a_stKeyWordTable[eNbKeyWord]
=
{

		#define M_DEFINE_KEYWORD(a,b,english,c,d,e,f) { d },
    #include "AI/DefKey.h"
	#undef M_DEFINE_KEYWORD
}
;

AI_tdp_fn_p_stKeyWordFunctionPtr fn_p_fn_pGetKeyWordFunctionPtr(enum tdeKeyWordId_ eKeyWordId)
{
  return(a_stKeyWordTable[eKeyWordId].p_fn_p_stKeyWordFunction);
}
