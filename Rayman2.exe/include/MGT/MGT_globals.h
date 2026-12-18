#ifndef __MGT_globals_h__
#define __MGT_globals_h__

#include "MGT/MGTStruc.h"

#undef EXTERN
#if !defined(D_MGT_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

/* 0x0050AC90 */
EXTERN short MGT_g_xMaxIndexOfActivatedMagnet;
EXTERN short g_lNbPendingMagnets;

/* 0x0050AC40 */
EXTERN MGT_tdstModifiedObject *g_aModifiedObjects[20];

/* 0x0050ACA0 */
EXTERN struct HIE_tdstSuperObject_ *MGT_g_aDEF_hActivatedMagnets[8];

#endif
