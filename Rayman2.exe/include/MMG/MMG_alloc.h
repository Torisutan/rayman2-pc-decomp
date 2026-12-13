#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* 0x516148 */
extern uint8_t MMG_g_bAllocDisabled;

#ifdef WIN32
#include <windows.h>

#endif
extern CRITICAL_SECTION g_csMmg;

void *__cdecl fn_p_vDynAlloc(uint32_t ulSize, unsigned char);
void  __cdecl fn_vDynFree(void *pUser, unsigned char);

#include "MMG/CpaMmg.h"

void  __cdecl Mmg_fn_vWriteOverflowCheckKey(void *pDst);
char  __cdecl Mmg_fn_b_cIsItEqualToOverflowCheckKey(const void *pGuard);

void *__cdecl fn_p_vDynRealloc(void *p_vMemBlock, unsigned long ulSize, unsigned char);

#ifdef __cplusplus
}
#endif
