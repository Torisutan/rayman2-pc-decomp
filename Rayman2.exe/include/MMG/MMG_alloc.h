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

void *__cdecl fn_p_vStaAlloc(unsigned long ulSize, unsigned char ulHeapId);
void  __cdecl fn_vStaFree(void *pUser, uint32_t ulHeapId);
void *__cdecl fn_p_vGenAlloc(unsigned long ulSize, unsigned char ucChannel);
void  __cdecl fn_vGenFree(void *p_vMmgBlock, unsigned char ucChannel);
void  __cdecl Mmg_fn_v_SetModeAlloc(uint8_t ucModuleId, uint8_t ucNewMode, unsigned char ucChannel);

void  __cdecl Mmg_fn_vWriteOverflowCheckKey(void *pDst);
char  __cdecl Mmg_fn_b_cIsItEqualToOverflowCheckKey(const void *pGuard);

void  __cdecl Mmg_fn_v_InitMmg(unsigned char ucModuleId,
                               unsigned char ucMaxBlocksNb,
                               unsigned long ulMaxNbDynamicMalloc);

void *__cdecl fn_p_vDynRealloc(void *p_vMemBlock, unsigned long ulSize, unsigned char);
void *__cdecl fn_p_vStaRealloc(void *p_vMemBlock, unsigned long ulSize, unsigned char ucChannel);
void *__cdecl fn_p_vGenRealloc(void *p_vMemBlock, unsigned long ulSize, unsigned char ucChannel);

#ifdef __cplusplus
}
#endif
