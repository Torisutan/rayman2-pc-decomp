#ifndef _PRF_H__
#define _PRF_H__

#include "acp_base.h"

#define PRF_fn_vStartChrono(Chrono,Data)
#define PRF_fn_vStopChrono(Chrono,Data)

#define PRF_fn_vIncreaseVariable(Var,Data,Inc)

#define PRF_fn_vSetIndependantVariable(Var,Inc)
#define PRF_fn_lGetIndependantVariable(Var)     0
#define PRF_fn_lIncIndependantVariable(Var,Inc)

#define PRF_fn_vReinitAllChrono()
#define PRF_fn_vDesInitProfileModule()
#define PRF_fn_vUpdateMonitorFrequency( _ulFrequency )

#endif
