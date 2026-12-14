#include "AI/AI_types.h"
#include "HIE/HIE_types.h"
#include "GAM/GAM_types.h"
#include "AI/AI_globals.h"
#include "AI/AI_Proto.h"
#include "SPO/HieExt.h"

void __cdecl fn_vReinitActors(HIE_tdxHandleToSuperObject hSuperObj);

void __cdecl AI_PC_fn_vReinitAIInDynamicWorlds(void)
{
    fn_vReinitActors(gp_stDynamicWorld);
    fn_vReinitActors(gp_stInactiveDynamicWorld);
}

void __cdecl fn_vReinitActors(HIE_tdxHandleToSuperObject hSuperObj)
{
    struct tdstEngineObject_ *p_stEngineObject;
    HIE_tdxHandleToSuperObject hChild, hNextChild;
    long i;

    if( (HIE_fn_ulGetSuperObjectType(hSuperObj) == HIE_C_ulActor) )
    {
        p_stEngineObject = (tdstEngineObject *)M_GetEngineObject(hSuperObj);
        if(p_stEngineObject->h_Brain)
            fn_vReinitAIWithFlags(M_pstGetMindOfBrain(p_stEngineObject->h_Brain),OTI_WhenGameStart);
    }
    else
        HIE_M_ForEachMovingChildOf( hSuperObj, hChild, hNextChild, i )
            fn_vReinitActors(hChild);
}
