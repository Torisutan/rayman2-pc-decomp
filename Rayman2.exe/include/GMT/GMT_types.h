#pragma once

#include "ACP/ACP_types.h"

#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"

/* 0x004B72B8 */
extern unsigned char g_ucGmtModuleId;

GMT_tdxHandleToGameMaterial    __cdecl GMT_fn_hCreateGameMaterial(void);
unsigned long                  __cdecl GMT_fn_b_ulIsValid(GMT_tdxHandleToGameMaterial _hMaterial);
void                           __cdecl GMT_fn_vSetVisualMaterial(GMT_tdxHandleToGameMaterial _hGameMat, ACP_tdxHandleOfMaterial _hVisualMat);
GMT_tdxHandleToCollideMaterial __cdecl GMT_fn_hGetCollideMaterial(GMT_tdxHandleToGameMaterial _hGameMat);
ACP_tdxBool                    __cdecl GMT_fn_xTestCollideIdentifierTypeOfGameMaterial(GMT_tdxHandleToGameMaterial _hGameMat, unsigned short _uwType);
ACP_tdxBool                    __cdecl GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(GMT_tdxHandleToGameMaterial _hGameMat, GMT_tdxMask _xType);
GMT_tdxMask                    __cdecl GMT_fn_hGetCollideMaterialIdentifier(GMT_tdxHandleToCollideMaterial _hCollideMat);
ACP_tdxBool                    __cdecl GMT_fn_xTestCollideMaterialTypeOfIdentifier(GMT_tdxHandleToCollideMaterial _hCollideMat, unsigned short _uwType);
ACP_tdxBool                    __cdecl GMT_fn_xMultipleTestCollideIdentifier(GMT_tdxHandleToCollideMaterial _hCollideMat, GMT_tdxMask _xType);

/* 0x00419B90 */
void                           __cdecl GMT_fn_vInitFor3DOS(void);
GMT_tdxHandleToGameMaterial    __cdecl GMT_fn_hCreateFor3DOS(void);
void                           __cdecl GMT_fn_vCopyFor3DOS(GMT_tdxHandleToGameMaterial _hDst,
                                                            GMT_tdxHandleToGameMaterial _hSrc);
void                           __cdecl GMT_fn_vDestroyFor3DOS(GMT_tdxHandleToGameMaterial _hOld);
void                           __cdecl GMT_fn_vResetEntireMask(GMT_tdxMask *_p_xMask);
void                           __cdecl GMT_fn_vSetMechanicsMaterial(GMT_tdxHandleToGameMaterial _hGameMat,
                                                                    DNM_tdxHandleToMecMatCharacteristics _hMechMat);
