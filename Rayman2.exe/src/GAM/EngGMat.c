#include "GMT/GMT_types.h"
#include "GAM/GAM_types.h"

/* 0x004A71A4 */
GMT_tdxHandleToGameMaterial GAM_PC_g_hEngineGameMaterial;

/* 0x00403430 */
void __cdecl GAM_PC_fn_vCreateEngineGameMaterial(void)
{
    GAM_PC_g_hEngineGameMaterial = GMT_fn_hCreateGameMaterial();
}
