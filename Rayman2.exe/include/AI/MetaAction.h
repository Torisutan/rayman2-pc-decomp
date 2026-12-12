#pragma once

#include "AI/AI_types.h"

#include "AI/ActConst.h"

#include "AI/CFast.h"

/* 0x00487D90 */
char *__cdecl szGetMetaActionTypeInParamFromId(enum tdeMetaActionId_ eMetaActionId);
tdp_fn_p_stMetaActionInitFunctionPtr __cdecl fn_p_fn_pGetMetaActionInitFunctionPtr(enum tdeMetaActionId_ eMetaActionId);
tdp_fn_ucMetaActionFunctionPtr __cdecl fn_p_fn_pGetMetaActionFunctionPtr(enum tdeMetaActionId_ eMetaActionId);

tdstNodeInterpret *__cdecl fn_p_stDefaultActionInit(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);
tdstNodeInterpret *__cdecl fn_p_stExecuteActionInit(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);
unsigned char __cdecl fn_ucExecuteAction(HIE_tdstSuperObject *p_SuperObjPerso);
unsigned char __cdecl fn_ucWaitEndOfAction(HIE_tdstSuperObject *p_SuperObjPerso);
unsigned char __cdecl fn_ucWaitEndOfAnim(HIE_tdstSuperObject *p_SuperObjPerso);
tdstNodeInterpret *__cdecl fn_p_stFrozenWaitInit(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);
unsigned char __cdecl fn_ucFrozenWait(HIE_tdstSuperObject *p_SuperObjPerso);
tdstNodeInterpret *__cdecl fn_p_stCamCineInit(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree);
unsigned char __cdecl fn_ucCamCineMoveAToBTgtC(HIE_tdstSuperObject *p_SuperObjPerso);
unsigned char __cdecl fn_ucCamCineMoveAToBTgtAC(HIE_tdstSuperObject *p_SuperObjPerso);
unsigned char __cdecl fn_ucCamCinePosATgtB(HIE_tdstSuperObject *p_SuperObjPerso);
unsigned char __cdecl fn_ucCamCinePosAMoveTgtBToC(HIE_tdstSuperObject *p_SuperObjPerso);
unsigned char __cdecl fn_ucCamCinePosATgtBTurnPosH(HIE_tdstSuperObject *p_SuperObjPerso);
unsigned char __cdecl fn_ucCamCinePosATgtBTurnTgtH(HIE_tdstSuperObject *p_SuperObjPerso);
unsigned char __cdecl fn_ucCamCinePosATgtBTurnPosV(HIE_tdstSuperObject *p_SuperObjPerso);
unsigned char __cdecl fn_ucCamCinePosATgtBTurnTgtV(HIE_tdstSuperObject *p_SuperObjPerso);
