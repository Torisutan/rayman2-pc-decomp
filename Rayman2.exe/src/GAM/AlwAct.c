#define D_AlwAct_StructureDefine
#include "GAM/GAM_types.h"
#include "HIE/HIE_types.h"
#include "GAM/AlwAct.h"

HIE_tdstSuperObject * fn_hGetCharacterInAlwaysActiveCharacterNode(tdxHandleToAlwaysActiveCharacterNode hCharNode)
{
	tdstAlwaysActiveCharacter *p_stCharNode;

	p_stCharNode = (tdstAlwaysActiveCharacter *)hCharNode;
	return (p_stCharNode->hAlwActSuperObject);
}

/* 0x00419BA0 */
unsigned int GAM_PC_fn_ulStdGameAlwaysActiveViaTwoHops(struct HIE_tdstSuperObject_ *p_stObjectChain)
{
    return (M_GetMSHandle(p_stObjectChain,StandardGame)->ucMiscFlags & GAM_C_AlwaysActive) >> 6;
}

tdxHandleToAlwaysActiveCharacterNode fn_hGetFirstAlwaysActiveCharNode(void)
{
   return( LST2_M_DynamicGetFirstElement(&g_stEngineStructure.hAlwaysActiveCharactersList));
}

tdxHandleToAlwaysActiveCharacterNode fn_hGetNextAlwaysActiveCharNode(tdxHandleToAlwaysActiveCharacterNode hCharNode)
{
	return( LST2_M_DynamicGetNextElement(hCharNode) );
}
