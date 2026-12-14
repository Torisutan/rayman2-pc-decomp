#include <stddef.h>

#include "GMT/GMT_types.h"
#include "GMT/GmtFunct.h"
#include "ACP/ACP_types.h"
#include "ERM/CpaError.h"

#include "GLI/Material.h"

#include "MMG/MMG_alloc.h"
#include "MMG/MMG_pubaccess.h"
#include "GEO/GEO_globals.h"
#include "GEO/GeoMem.h"

#define ERM_fn_ucInitErrMsg_call     Erm_fn_ucInitErrMsg
#define ERM_fn_uwCheckError_call     Erm_fn_uwCheckError
#define ERM_fn_vClearLastError_call  Erm_fn_ClearLastError
#define ERM_fn_vUpdateLastError_call Erm_fn_v_UpdateLastError

#define gmt_pal_ch        g_ucGEOModuleId        /* 0x0049FBBC */
#define gmt_pal_mode      g_ucGEOMMemMallocMode  /* 0x0049FBC0 */
#define gmt_pal_dbg_flag  GEO_g_bDynamicAllocation  /* 0x00501524 */

#define gmt_pal_bounds_lo (MMG_g_p_GmtPalBlockInfo->p_cBeginBlock)
#define gmt_pal_bounds_hi (MMG_g_p_GmtPalBlockInfo->p_cEndBlock)
#define gmt_erm_diag_flag g_ucMmgModuleId   /* 0x004A11C4 */

#include "MEC/hMecMatC.h"

GMT_tdxHandleToGameMaterial __cdecl GMT_fn_hCreateFor3DOS(void)
{
    GMT_tdxHandleToGameMaterial hNewGameMaterial;

    GEO_M_CPAMalloc(hNewGameMaterial, GMT_tdxHandleToGameMaterial, sizeof(struct GMT_tdstGameMaterial_), E_uwGEONotEnoughtMemory);

    if (hNewGameMaterial != NULL)
    {

        DNM_fn_vInvalidateMatCharacteristics(&(hNewGameMaterial->hMechanicsMaterial));
        hNewGameMaterial->hVisualMaterial = (ACP_tdxHandleOfMaterial)NULL;
        hNewGameMaterial->hSoundMaterial = (SND_tdxHandleToSoundMaterial)GMT_C_InvalidSoundMaterial;
        hNewGameMaterial->hCollideMaterial = (GMT_tdxHandleToCollideMaterial)GMT_C_InvalidCollideMaterial;
        return hNewGameMaterial;
    }
    return NULL;
}

/* 0x0042DCD0 */
void __cdecl GMT_fn_vCopyFor3DOS(GMT_tdxHandleToGameMaterial _hDst,
                                  GMT_tdxHandleToGameMaterial _hSrc)
{
    ACP_tdxHandleOfMaterial hVisual;
    ACP_tdxHandleOfMaterial hCopyOfVisual;

    hVisual = GMT_fn_hGetVisualMaterial(_hSrc);
    GLI_xDuplicateMaterial (&hCopyOfVisual,hVisual);
    GMT_M_vSetVisualMaterial(_hDst, hCopyOfVisual);
    GMT_M_vSetSoundMaterial(_hDst, GMT_M_hGetSoundMaterial(_hSrc));
    GMT_M_vSetCollideMaterial(_hDst, GMT_M_hGetCollideMaterial(_hSrc));
    GMT_M_vSetMechanicsMaterial(_hDst, GMT_M_hGetMechanicsMaterial(_hSrc));
}

/* 0x0042DD10 */
void __cdecl GMT_fn_vDestroyFor3DOS(GMT_tdxHandleToGameMaterial _hOld)
{

    Mmg_fn_v_SetModeAlloc(gmt_pal_ch, gmt_pal_mode, 0);

    if (gmt_pal_dbg_flag != 0)
    {
        Mmg_fn_vGiveInformationBlock(gmt_pal_ch, gmt_pal_mode, (void *)MMG_g_p_GmtPalBlockInfo);

        if ((char *)_hOld <  (char *)gmt_pal_bounds_lo ||
            (char *)_hOld >  (char *)gmt_pal_bounds_hi)
        {
            Mmg_fn_v_SetModeAlloc(gmt_pal_ch, 0xff, 0);
        }
    }

    fn_vGenFree((void *)_hOld, 0);

    if (ERM_fn_uwCheckError_call(gmt_erm_diag_flag, 0) != 0)
    {
        ERM_fn_vClearLastError_call(0);
        ERM_fn_vUpdateLastError_call(  4,
                                       gmt_pal_ch,
                                       0,
                                       5,
                                       (long)C_lErmNoDebugData,
                                       0xff,
                                       0xff,
                                       (char *)0);
    }
}

ACP_tdxHandleOfMaterial __cdecl GMT_fn_hGetVisualMaterial(GMT_tdxHandleToGameMaterial _hGameMat);
