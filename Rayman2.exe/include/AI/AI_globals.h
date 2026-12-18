#ifndef __AI_globals_h__
#define __AI_globals_h__

#undef EXTERN
#if !defined(D_AI_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

extern char gcGlobAleat;   /* 0x004A7070 */

/* 0x004A544C */
extern char AI_CAM_gs_cCanTestStatic;

EXTERN char AI_CAM_c_RefAxisIsAlreadyComputed;
EXTERN char AI_CAM_c_NoDynChangeTheta;
EXTERN long AI_MAGIC_iPoints;
EXTERN long AI_MAGIC_iPointsMax;
EXTERN float AI_AIR_xPoints;
EXTERN float AI_AIR_xPointsMax;
EXTERN unsigned long AI_g_xMask;
extern unsigned long AI_PC_g_ulReinitAIAtLevelChange;
EXTERN unsigned char bSomethingDone;

/* 0x4B9B68 */
EXTERN long AI_PAD_lCurXValue;
EXTERN long AI_PAD_lCurYValue;

#endif

#undef EXTERN
#if !defined(D_AI_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

extern int iNumLoop;

#define AI_g_p_stMainActor             (g_stEngineStructure.g_hNextMainActor)

#undef EXTERN
#if !defined(D_AI_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

struct AI_tdstIntelligence_;
EXTERN struct AI_tdstIntelligence_ *g_p_stIntelligence;

#undef EXTERN
#if !defined(D_AI_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

EXTERN unsigned char g_ucNRule;

extern long  AI_TEXT_gai_IntParameters[10];
extern float AI_TEXT_gax_RealParameters[10];

#define AI_OPT_p_stLanguageTable  ((char *)g_stEngineStructure.p_stLanguageTable)
