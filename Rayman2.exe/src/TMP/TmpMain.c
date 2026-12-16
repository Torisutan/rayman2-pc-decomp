#define D_TMP_VariableDefine

#include "ERM/CpaError.h"

#include "TMP/Tmp_Ext.h"
#include "TMP/ErmTmp.h"
#include "MMG/MMG_alloc.h"
#include "MMG/CpaMmg.h"

/* 0x0045dbb0 */
void TMP_fn_vFirstInit(void)
{
    if (g_ucTMPModuleId == 0xff)
        g_ucTMPModuleId = Erm_fn_ucInitErrMsg();
    Mmg_fn_v_InitMmg(g_ucTMPModuleId, 2, 0x186a0);
    Mmg_fn_cCheckAlignmentValidity();
}
