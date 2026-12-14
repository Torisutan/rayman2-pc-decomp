#include "GLI/Memory.h"
#include "MMG/MMG_alloc.h"
#include "MMG/MMG_globals.h"
#include "MMG/CpaMmg.h"

#include <string.h>

#include "ERM/CpaError.h"

#include "TMP/ErmTmp.h"
#include "TMP/TmpMem.h"

/* 0x0045DBE0 */
void __cdecl TMP_fn_vCreateFixMemory(unsigned long ulSize)
{
    Mmg_fn_vInitSpecificBlock(0, g_ucTMPModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucTMPModuleId],
                              ulSize, 100000, 1, 0);
    TMP_g_ucMemoryBlock = 0;
}

/* 0x0045DC20 */
void __cdecl TMP_fn_vCreateLevelMemory(unsigned long ulSize)
{
    Mmg_fn_vInitSpecificBlock(1, g_ucTMPModuleId, g_a_p_stMmgModuleBlocksInfo[g_ucTMPModuleId],
                              ulSize, 100000, 1, 0);
    TMP_g_ucMemoryBlock = 1;
}
/* 0x0045DC60 */
void *__cdecl TMP_fnp_vMalloc(unsigned long ulSize)
{
    void *pUser = NULL;
    static unsigned char ucDynamicAlloc = FALSE;

    Mmg_M_SetModeAlloc4Ch(TMP,(unsigned char)TMP_g_ucMemoryBlock,C_ucMmgDefaultChannel);
    if (ucDynamicAlloc == 0) {
        pUser = Mmg_fn_p_vAlloc4Ch(ulSize,C_ucMmgDefaultChannel);
        if (pUser != NULL) {
            goto zero_allocation;
        }
    }

    M_TMPWarningError(E_uwTMPMallocFailed);

zero_allocation:

    memset(pUser, 0, ulSize);
    return pUser;
}

void __cdecl TMP_fn_vFree(void **ppUser)
{
    if (*ppUser == NULL) {
        M_TMPInformationError(E_uwTMPFreeNullPointer);
    }

    Mmg_M_SetModeAlloc4Ch(TMP,(unsigned char)TMP_g_ucMemoryBlock,C_ucMmgDefaultChannel);
    fn_vGenFree(*ppUser, 0);
    *ppUser = NULL;
}
