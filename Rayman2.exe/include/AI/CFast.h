#ifndef __AI_CFAST_H__
#define __AI_CFAST_H__

#include "AI/TypePtr.h"
#include "AI/ConvCst.h"

#ifndef _AI_LIB_
#define _AI_LIB_
#endif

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

#endif
