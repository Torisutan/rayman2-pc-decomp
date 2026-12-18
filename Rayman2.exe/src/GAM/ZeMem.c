#include "GAM/GAM_types.h"
#include "MMG/MMG_alloc.h"

#include "MMG/CpaMmg.h"
#include "GAM/Structur/MemGame.h"

/* 0x004077A0 */
void __cdecl fn_vFirstInitGameMemory(void)
{
    Mmg_M_InitMmg(Game);
    Mmg_fn_cCheckAlignmentValidity();
}

void fn_vLastDesinitGameMemory(void)
{
}
#include "GAM/GAM_globals.h"

/* 0x004077c0 */
void __cdecl GAM_fn_vSetGameMemoryInFix(void)
{
    GAM_g_ucHLMMemoryBlock = 0;
}
#include "GAM/GAM_globals.h"

void __cdecl GAM_fn_vSetGameMemoryInLevel(void)
{
    GAM_g_ucHLMMemoryBlock = 1;
}
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"

/* 0x004077E0 */
void *fnp_vGameMallocInHLM(unsigned long ulSize)
{
    void *pMem;

    if (ulSize == 0) {
        M_GameFatalError(E_uwGameGameMallocBadSize);
    }
    if (GAM_g_ucHLMMemoryBlock > 1) {
        M_GameFatalError(E_uwGameGameMallocBadBlock);
    }
    Mmg_fn_v_SetModeAlloc(g_ucGameModuleId, GAM_g_ucHLMMemoryBlock, 0);
    pMem = fn_p_vGenAlloc(ulSize, 0);
    if (pMem == NULL) {
        M_GameFatalError(E_uwGameGameMallocAlloc);
    }
    memset(pMem, 0, ulSize);
    return pMem;
}

void __cdecl fn_vGameFreeInHLM(void *p_vPointer)
{
	if (p_vPointer==NULL)
	{
		M_GameInformationError(E_uwGameGameFreeNullPointer);

		return;

	}

	Mmg_M_SetModeAlloc4Ch(Game,(unsigned char)GAM_g_ucHLMMemoryBlock,C_ucMmgDefaultChannel);
	Mmg_fn_vFree4Ch(p_vPointer,C_ucMmgDefaultChannel);
}
#include "GLI/texture_lifecycle.h"
#include "GEO/GeoMem.h"
#include "AI/AI_Proto.h"
#include "SAI/Sai_main.h"
#include "GAM/Structur/MemGame.h"
#include "GAM/ZeMem.h"

/* 0x00407920 */
void fn_vFreeLevelAllowedMemory(void)
{
unsigned char i;

    GLI_TEX_vKillMemoryChannel(2);
    if (SNA_fn_ucGetLoadType() == 0)
    {
        for (i = E_ucFirstLevelMemoryBlock ; i <= E_ucLastLevelMemoryBlock ; i++)
        {
            Mmg_M_FreeBlock(Game,i);
            Mmg_M_DeleteBlock(Game,i);
        }

        GEO_xDeleteMemoryChannel(ACP_LevelMemoryChannel);
        fn_vFreeAILevelMemory();
        fn_vDeleteAILevelMemory();
        SAI_fn_vDeleteLevelMemory();
    }
    else if (SNA_fn_ucGetLoadType() == 1)
    {
        SAI_fn_vFreeLevelMemory();
    }
    GEO_xSelectMemoryChannel(ACP_FixMemoryChannel);
    AI_fn_vAIUseFixMemory();
    GAM_fn_vSetGameMemoryInFix();
}
