#pragma once

#include "MGT/MGTStruc.h"

#ifdef __cplusplus
extern "C" {
#endif

void __cdecl MGT_PC_fn_vUnlinkMagnetModification(MGT_tdstMagnetModification *p_stMod);
void __cdecl MGT_PC_fn_vLinkMagnetModification(MGT_tdstMagnetModification *p_stMod);
void __cdecl MGT_fn_vDeleteModifiedObject(short sModuleIdx);
void __cdecl MGT_fn_vDeleteMagnetModification(MGT_tdstMagnetModification *p_stMod);
MGT_tdstMagnetModification *__cdecl MGT_fn_hCreateMagnetModification(short sActivatedMagnet, short sModuleIdx);

void __cdecl MGT_fn_vDestroySubByTag(short sModuleIdx, short sSubTag);
void __cdecl MGT_fn_vDeleteModifiedObjectIfNeeded(short sModuleIdx);
MGT_tdstMagnetModification *__cdecl MGT_PC_fn_p_stFindOrAllocMagnetModification(short sSubTag, short sModuleIdx, void *p_stGeo);
void __cdecl MGT_fn_vClearSubBitmapA(void *p_stSub);
void __cdecl MGT_fn_vClearSubBitmapB(void *p_stSub);
unsigned char __cdecl MGT_fn_bIsSubBitmapANonZero(void *p_stSub);

#ifdef __cplusplus
}
#endif
