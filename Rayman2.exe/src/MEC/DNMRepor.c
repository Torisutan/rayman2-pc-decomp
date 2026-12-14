#include "ACP/ACP_types.h"
#include "DNM/DNM_types.h"
#include "POS/POS_types.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "MEC/MEC.h"
#include "MEC/MECTools.h"
#include "GMT/GmtFunct.h"

#define MEC_M_hGetMechanicsMaterial(_hGameMat) \
    GMT_fn_hGetMechanicsMaterial((GMT_tdxHandleToGameMaterial)(_hGameMat))

#include "MEC/MECDef.h"
#include "HIE/HieSpObj.h"
#include "GAM/GAM_types.h"

#pragma optimize("y", off)
#pragma optimize("", on)

#pragma optimize("y", off)
#pragma optimize("", on)

#include "GAM/Actions/StdGame.h"

#ifndef HIE_fn_bIsSuperObjectValid
#define HIE_fn_bIsSuperObjectValid(_hSO)  ((_hSO) != (HIE_tdstSuperObject *)0)
#endif

#include <string.h>
DNM_tdstReport *__cdecl DNM_p_stReportDefaultInit(DNM_tdstReport *_p_stReport)
{
    memset ( _p_stReport, 0, sizeof(DNM_tdstReport) );

    return _p_stReport;
}

#include "MEC/dnmdynam.h"

#include "MEC/mbase.h"
#include "MEC/dnmdynam.h"

#include "HDL/HDL.h"
