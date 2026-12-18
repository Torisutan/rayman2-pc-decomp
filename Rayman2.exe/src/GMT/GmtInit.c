#include <stddef.h>

#include "GMT/GMT_types.h"
#include "GMT/GmtFunct.h"
#include "GMT/GmtProto.h"
#include "ACP/ACP_types.h"
#include "ERM/CpaError.h"

/* 0x004B72BC */
typedef GMT_tdxHandleToGameMaterial (*GMT_tdfn_hVirtualCreate)(void);
typedef void (*GMT_tdfn_vVirtualDestroy)(GMT_tdxHandleToGameMaterial);
typedef void (*GMT_tdfn_vVirtualCopy)(GMT_tdxHandleToGameMaterial, GMT_tdxHandleToGameMaterial);

GMT_tdfn_hVirtualCreate GMT_p_fn_hVirtualCreate = NULL; /* 0x004B72B8 */
GMT_tdfn_vVirtualDestroy GMT_p_fn_vVirtualDestroy = NULL; /* 0x004B72BC */
GMT_tdfn_vVirtualCopy GMT_p_fn_vVirtualCopy = NULL; /* 0x004B72C0 */

/* 0x0042DAA0 */
void __cdecl GMT_fn_vInitFor3DOS(void)
{
    GMT_p_fn_hVirtualCreate = &GMT_fn_hCreateFor3DOS;
    GMT_p_fn_vVirtualCopy   = &GMT_fn_vCopyFor3DOS;

    GMT_p_fn_vVirtualDestroy = &GMT_fn_vDestroyFor3DOS;
    GMT_fn_vInitGameMaterialErrorAndMemory();
}
