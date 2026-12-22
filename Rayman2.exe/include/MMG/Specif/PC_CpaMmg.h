#ifndef MMG_SPECIF_PC_CPAMMG_H
#define MMG_SPECIF_PC_CPAMMG_H

#ifdef WIN32
#include <windows.h>
#endif

extern CRITICAL_SECTION g_csMmg;   /* 0x0050B0C0 */

#define MMG_PC_M_ulGetCurrentThreadId() GetCurrentThreadId()

#endif
