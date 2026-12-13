#ifndef __AI_CFAST_H__
#define __AI_CFAST_H__

#include "AI/TypePtr.h"
#include "AI/ConvCst.h"
#include "AI/AI_types.h"

#ifndef _AI_LIB_
#define _AI_LIB_
#endif

#define C_MAX_SIZE_FUNCTION_EDITOR_NAME 50
#define C_MAX_SIZE_FUNCTION_SCRIPT_NAME 41
#define C_MAX_FUNCTION_NB_IN_PARAM 6
#define C_MAX_FUNCTION_NB_OUT_PARAM 1
typedef struct tdstFunctionEntry_
{
#if defined(ACTIVE_EDITOR)

    char szFunctionEditorName[C_MAX_SIZE_FUNCTION_EDITOR_NAME+1];
    char szFunctionEditorName_En[C_MAX_SIZE_FUNCTION_EDITOR_NAME+1];
#endif
#if defined (AI_USE_SCRIPT)

    char szFunctionScriptName[C_MAX_SIZE_FUNCTION_SCRIPT_NAME+1];
#endif
#if defined(_AI_LIB_)

    AI_tdp_fn_p_stFunctionFunctionPtr p_fn_p_stFunctionFunction;
#endif
#if defined (AI_USE_SCRIPT) || defined (U64_AIDEBUG)

	char szFunctionTypeInParam[C_MAX_FUNCTION_NB_IN_PARAM+1];

	char szFunctionTypeOutParam[C_MAX_FUNCTION_NB_OUT_PARAM+1];
#endif
	unsigned char bUltraFunctionFlag;

#ifdef PROFILE_IA
	unsigned long ulCallCtr;
	unsigned long ulTimeCtr;
	unsigned long ulOwnTimeCtr;
#endif
} tdstFunctionEntry;
extern tdstFunctionEntry a_stFunctionTable[] ;

#define C_MAX_SIZE_META_ACTION_SCRIPT_NAME 37
#define C_MAX_SIZE_META_ACTION_EDITOR_NAME 80
#define C_MAX_NB_META_ACTION_PARAM		   C_MAX_NB_PARAM

typedef struct tdstMetaActionEntry_
{
#if defined(ACTIVE_EDITOR)

    char szMetaActionEditorName[C_MAX_SIZE_META_ACTION_EDITOR_NAME+1];
    char szMetaActionEditorName_En[C_MAX_SIZE_META_ACTION_EDITOR_NAME+1];
#endif
#if defined (AI_USE_SCRIPT)

    char szMetaActionScriptName[C_MAX_SIZE_META_ACTION_SCRIPT_NAME+1];
#endif
#if defined(_AI_LIB_)

    tdp_fn_p_stMetaActionInitFunctionPtr p_fn_p_stMetaActionInitFunction;

    tdp_fn_ucMetaActionFunctionPtr p_fn_ucMetaActionFunction;
#endif

    char szMetaActionTypeParam[C_MAX_NB_META_ACTION_PARAM+1];
} tdstMetaActionEntry;

extern tdstMetaActionEntry a_stMetaActionTable[] ;

#define C_MAX_SIZE_PROCEDURE_EDITOR_NAME 50
#define C_MAX_SIZE_PROCEDURE_SCRIPT_NAME 40

#define C_MAX_PROCEDURE_NB_PARAM 8

typedef struct tdstProcedureEntry_
{
#if defined(ACTIVE_EDITOR)

    char szProcedureEditorName[C_MAX_SIZE_PROCEDURE_EDITOR_NAME+1];
    char szProcedureEditorName_En[C_MAX_SIZE_PROCEDURE_EDITOR_NAME+1];
#endif
#if defined (AI_USE_SCRIPT)

    char szProcedureScriptName[C_MAX_SIZE_PROCEDURE_SCRIPT_NAME+1];
#endif
#if defined(_AI_LIB_)

    AI_tdp_fn_p_stProcedureFunctionPtr p_fn_p_stProcedureFunction;
#endif
#if defined (AI_USE_SCRIPT) || defined (U64_AIDEBUG)

	char szProcedureTypeParam[C_MAX_PROCEDURE_NB_PARAM+1];
#endif
	unsigned char bUltraProcedureFlag;

#ifdef PROFILE_IA
	unsigned long ulCallCtr;
	unsigned long ulTimeCtr;
	unsigned long ulOwnTimeCtr;
#endif
} tdstProcedureEntry;

extern tdstProcedureEntry a_stProcedureTable[] ;

typedef struct tdstTypeEntry_
{
  AI_tdp_fn_p_stEvalTypePtr p_fn_p_stEvalTypePtr;
} tdstTypeEntry;

extern tdstTypeEntry a_stTypeTable[] ;

#endif
