#include "AI/AI_types.h"
#include "GAM/GameEng.h"
#include "AI/StrIntel.h"
#include "AI/EnumType.h"
#include "GMT/GMT_types.h"
#include "GAM/Actions/CollSet.h"
#include "ERM/CpaError.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "MMG/MMG_globals.h"
#include "AI/AI_globals.h"
#include "AI/GSParam.h"
#include "GAM/GAM_types.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/PlayAnim.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/ToolCam.h"
#include "AI/CAM_Tool.h"
#include "GAM/TYPECAM.H"
#include "HIE/HIE_types.h"
#include "GAM/Actions/MSMag.h"
#include "GAM/Actions/MSWay.h"
#include "GAM/Actions/MSPrtSrc.h"
#include "GAM/effect.h"
#include "GAM/Actions/MSSound.h"
#include "SND/sndtype.h"
#include "SND/sndreal.h"
#include "GAM/HitPts.h"
#include "GAM/Caps.h"
#include "GLI/Proj.h"
#include "GLI/light.h"
#include "GLI/GLI_globals.h"
#include "GAM/GAM_globals.h"
#include "MEC/MECPfm.h"
#include "AI/WPgraphe.h"
#include "GAM/Actions/MSlight.h"
#include "AI/CAM_Tool.h"
#include "GEO/GeoObj.h"
#include "MEC/MEC.h"
#include "MEC/DNMSurSt.h"
#include "MEC/MECTools.h"
#include "GMT/GmtFunct.h"
#include "SCT/Sector.h"
#include "MTH/MTH_xNeg.h"
#if defined(RAYMAN2_LANGUAGE_ONCE)
#include "GAM/GAM_langonce.h"
#endif

#include "AI/ActTable.h"
#include "AI/Intell.h"

#include "MEC/MecBase.h"

#include "GAM/Clock.h"

#include "IPT/IPT_Main.h"

#include "IPT/IPT_Def.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM/PlayAnim/Anim.h"

#include "AI/AI_Struc.h"
#include "AI/List.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieDef.h"

#define HIE_fn_bIsSuperObjectValid(hSuperObject) ((hSuperObject)!=HIE_C_InvalidSuperObject)
#include "GAM/Actions/3dData.h"

#include "AI/AITools.h"
#include "PRT/PRT_types.h"

#define AI_PROC_xReadReal(v)  ((v)->eType == 8 ? (v)->uParam.xValue : (float)(v)->uParam.lValue)

#include "AI/CFast.h"
#define AI_M_ucGetProcedureUltra(eProcedureId)   (a_stProcedureTable[eProcedureId].bUltraProcedureFlag)

#define AI_g_p_stUltraOperatorPerso  g_hCurrentSuperObjPerso

#define AI_MAGNET_ON           1
#define AI_MAGNET_GROWING      2
#define AI_MAGNET_RECOVERING   3

#include "MGT/MGTProto.h"
#include "AI/AI_Erm.h"
#include "AI/AIMacros.h"

#define AI_PRT_hMSPrtSrc(perso)  M_GetMSHandle((perso), MSPrtSrc)

#include "GLI/watrplan.h"

#define AI_M_p_stMindRaw(obj)  AI_M_stGetMindOfSuperObj(obj)

#define AI_C_ACTION_CHANGE_COMPORT            8

#include "GAM/PlayAnim/PlayAnim.h"
#include "DNM/DNM_types.h"
#define AI_C_ACTION_ENGINE_STOP_RULE        2

#include "GAM/Objinit.h"

#include "GAM/ia_dnm.h"

#include "GAM/ObjsTbls.h"

#include "GAM/ChanList.h"

#define AI_C_EM_ModeStoppingProgram  2
#define AI_xDegToRad            (*(const float *)&AI_xDegToRad_bits)
#define AI_x0_001               (*(const float *)&AI_x0_001_bits)

#include "AI/ActConst.h"
#define AI_C_VALID_GET  1
#include "AI/DsgMem.h"

#include "GLI/Material.h"

#include "AGO/AGO_pub.h"

#include "GAM/GamOpt.h"

#define AI_M_g_h_StdCamCaracter    (g_stEngineStructure.h_StdCamCaracter)

#define AI_3D_xDegToRad  AI_xDegToRad   /* 0x0049CBF0 */
#define AI_3D_xEpsilon   AI_x0_001      /* 0x0049CBF4 */
#define AI_3D_xOne       (*(const float *)&AI_3D_xOne_bits)

#define AI_3D_M_pGlobalMatrix(so)  HIE_fn_hGetSuperObjectGlobalMatrix((so))
#define AI_3D_M_pEngineObj(so)     HIE_fn_hGetSuperObjectObject((so))
#define AI_3D_M_hDynam(so)         (((struct tdstEngineObject_ *)AI_3D_M_pEngineObj(so))->h_Dynam)

#include "AI/GSParam.h"

#include "SND/sound3D.h"

#include "GAM/Basic.h"

#define AI_SPO_g_p_stMainActor                 GAM_PC_g_hMainCharacterSO
#define AI_SPO_x0_001  (*(const float *)&AI_SPO_x0_001_bits)
#define AI_SPO_x0_01   (*(const float *)&AI_SPO_x0_01_bits)
#define AI_SPO_x0_001565                       (*(const float *)&AI_SPO_x0_001565_bits)
#include "GAM/Actions/SectInfo.h"
#include "GLD/GLD_Pub.h"

#include "GEO/Element.h"
#define AI_ZDX_xDegToRad   AI_xDegToRad   /* 0x0049CBF0 */

#include "AI/AI_Struc.h"
#include "AI/List.h"
#include "GAM/PlayAnim.h"
#include "AI/CAM_Base.h"
#include "HIE/HieSpObj.h"

#include "ISI/ISI_Ext.h"
#include "GLI/VisuSet.h"
#include "GLI/Object.h"
#include "SPO/HieExt.h"

#include "GAM/TextFrmt.h"

#include "MOR/MOR.h"

#include "GLI/Init_Gli_helpers.h"

#include "GAM/STRUCTUR/Engmode.h"

#define AI_DAT_xGlobalMecReal0  MEC_g_xBaseCoeff
#define AI_DAT_xGlobalMecReal1  MEC_g_xWalkCoeff

#include "MEC/dnmdynam.h"

#pragma optimize("y", off)
#pragma optimize("", on)

#include "GAM/Micros.h"

#include "SND/sndldbin.h"

#include "GLI/Brightness.h"

#define C_Pad_DefaultXMinCalibration -50
#define C_Pad_DefaultXMaxCalibration 50
#define C_Pad_DefaultYMinCalibration -50
#define C_Pad_DefaultYMaxCalibration 50

/* 0x4A708C */
extern void (__cdecl *AI_PC_g_a2_pfnPadCheat[2])(void);
#define AI_PAD_pfnCheat          (AI_PC_g_a2_pfnPadCheat[1])

#include "MTH/MTH_Real.h"

#include "GAM/GAM_pc.h"
#include "GLI/Memory.h"

#define AI_C_xDegToRad   AI_xDegToRad   /* 0x0049CBF0 */
#define AI_C_xMilli      AI_x0_001      /* 0x0049CBF4 */

#include "GAM/STRUCTUR/Engmode.h"

#include "GAM/PlayAnim/PlayAnim.h"

/* 0x00487FD0 */
tdstNodeInterpret *__cdecl fn_p_stPrepareMorph(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    ACP_tdxIndex    xStartIndexInObjectTable;
    ACP_tdxIndex    xEndIndexInObjectTable;
    int             iNbMillisecond;
    unsigned char   ucMorphType;
    ACP_tdxIndex    xChannelIndex;
    AI_tdstGetSetParam	stValue [5];

    enum tdeProcedureId_ eProcId=M_eProcedureIdInterpret(p_stTree-1);

    HIE_tdstSuperObject *hNewSuperObjPerso;
    fn_vGetUltraOperatorPerso (fn_ucGetProcedureUltraOperator(eProcId),p_SuperObjPerso,&hNewSuperObjPerso);

    M_EvalNextParameter(&stValue[0]);
    M_EvalNextParameter(&stValue[1]);
    M_EvalNextParameter(&stValue[2]);
    M_EvalNextParameter(&stValue[3]);
    M_EvalNextParameter(&stValue[4]);

    xStartIndexInObjectTable = M_GetSetParam_lValue(&stValue[0]);
    xEndIndexInObjectTable   = M_GetSetParam_lValue(&stValue[1]);
    iNbMillisecond           = M_GetSetParam_lValue(&stValue[2]);
    ucMorphType              = M_GetSetParam_lValue(&stValue[3]);
    xChannelIndex            = M_GetSetParam_lModuleValue(&stValue[4]);

    if (MOR_fn_xPrepareMorph (p_SuperObjPerso, xStartIndexInObjectTable, xEndIndexInObjectTable,
                              iNbMillisecond, 0, iNbMillisecond, ucMorphType, xChannelIndex) == -1)
    {
        M_AIWarningErrorAndNeverStopForDebug(E_uwAIWarningScriptError, C_ucErmOpenInfoWindow,
                                             "Morphing requires two objects with the same number of points");
    }

    return (p_stTree);
}

/* 0x004880B0 */
tdstNodeInterpret *__cdecl fn_p_stStopMorph(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_  eProcId = M_eProcedureIdInterpret(p_stTree-1);
    AI_tdstGetSetParam    stParam;
    HIE_tdstSuperObject  *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    MOR_fn_xStopMorph(p_SuperObjPerso, stParam.uParam.uwValue);
    return p_stTree;
}

/* 0x00488100 */
tdstNodeInterpret *__cdecl fn_p_stIsMorphing(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, long *p_lValue)
{
    enum tdeCondId_      eCondId = M_eCondIdInterpret(p_stTree - 1);
    HIE_tdstSuperObject *hNewSuperObjPerso;
    AI_tdstGetSetParam   stValue;

    fn_vGetUltraOperatorPerso(
        fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);

    p_stTree  = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    *p_lValue = (long)MOR_fn_bIsChannelMorphed(
                           p_SuperObjPerso, M_GetSetParam_lValue(&stValue));

    return p_stTree;
}

/* 0x00488160 */
tdstNodeInterpret *__cdecl fn_p_stMorphing(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_  eProcId = M_eProcedureIdInterpret(p_stTree-1);
    AI_tdstGetSetParam    stValue[4];
    tdstNodeInterpret *p_stNode;
    HIE_tdstSuperObject  *hNewSuperObjPerso;
    ACP_tdxIndex          xStartIndexInObjectTable, xEndIndexInObjectTable, xRatio, xChannelIndex;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcId), p_SuperObjPerso, &hNewSuperObjPerso);

    p_stNode = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[0]);
    p_stNode = fn_p_stEvalTree(p_SuperObjPerso, p_stNode, &stValue[1]);
    p_stNode = fn_p_stEvalTree(p_SuperObjPerso, p_stNode, &stValue[2]);
    p_stNode = fn_p_stEvalTree(p_SuperObjPerso, p_stNode, &stValue[3]);
    xStartIndexInObjectTable = stValue[0].uParam.lValue;
    xEndIndexInObjectTable   = stValue[1].uParam.lValue;
    xRatio                   = stValue[2].uParam.lValue;
    xChannelIndex            = stValue[3].uParam.lValue;

    if (MOR_fn_xMorphing(p_SuperObjPerso, (ACP_tdxIndex)(xStartIndexInObjectTable - 1),
                         (ACP_tdxIndex)(xEndIndexInObjectTable - 1), xRatio, xChannelIndex) == -1) {
        M_AIWarningErrorAndNeverStopForDebug(E_uwAIWarningScriptError, C_ucErmOpenInfoWindow,
                                             "Morphing requires two objects with the same number of points");
    }
    return p_stNode;
}

#include "IPO/IPOHandl.h"
#include "IPO/IPOProto.h"
#include "PO/POProto.h"
