#ifndef RAYMAN2_GAM_ACTIONS_MSPRTSRC_H
#define RAYMAN2_GAM_ACTIONS_MSPRTSRC_H

#include "cpa_expt.h"
#include "ACP/ACP_types.h"
#include "MTH/MTH3D.h"
#include "PRT/PrtSrc.h"
#include "PRT/PRT_types.h"
#include "PRT/PrtEnv.h"
#include "GAM/GAMHandl.h"
#include "GAM/InitEnum.h"
struct tdstEngineObject_;

typedef struct tdstParticleGenerator_
{
   PRT_tdstParticlesSource *        p_stPrtSrc;
   PRT_tdstParticlesSystem *        p_stPrtSys;
   PRT_tdstParticlesEnvironment *   p_stPrtEnv;
   long                             lEnvironmentMask;
   MTH3D_tdstVector                 stMinPoint;
   MTH3D_tdstVector                 stMaxPoint;
   unsigned char                    ucLinkedToEnvironment;

	unsigned long					ulLinkedPrtGenMask;
	struct tdstParticleGenerator_	*p_stLinkedPrtGen;

} tdstParticleGenerator;

struct tdstMSPrtSrc_
{
   tdstParticleGenerator *          p_stParticleGenerator;

   GAM_tdxHandleToWaterStreakEffect hWaterStreakGenerator;
   unsigned char                    ucGeneratorActivation;
   unsigned char                    ucCanGenerate;

   GAM_tdxHandleToFootPathEffect	hFootPath;

};

typedef struct tdstMSPrtSrc_ * MS_tdxHandleToMSPrtSrc;

/* 0x00414680 */
extern CPA_EXPORT unsigned long fn_ulMSPrtSrcSizeOf();
extern CPA_EXPORT void fn_vMSPrtSrcAlloc(struct tdstEngineObject_ *p_stObject);
extern CPA_EXPORT MS_tdxHandleToMSPrtSrc fn_h_MSPrtSrcRealAlloc();
extern CPA_EXPORT void fn_vMSPrtSrcFree(struct tdstEngineObject_ *p_stObject);
extern CPA_EXPORT void fn_vMSPrtSrcInit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern CPA_EXPORT void fn_vMSPrtSrcDesinit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern CPA_EXPORT void fn_vMSPrtSrcCopyClone(struct tdstEngineObject_ * _p_stObjectDest,struct tdstEngineObject_ * _p_stObjectSrc);

/* 0x0042DB20 */
extern CPA_EXPORT void fn_p_stMSPrtSrcSetGenerator(MS_tdxHandleToMSPrtSrc h_MSPrtSrc,tdxHandleToParticleGenerator _hPrtGenerator);
/* 0x00414990 */
extern CPA_EXPORT void fn_vMSPrtSrcSetGeneratorActivation(MS_tdxHandleToMSPrtSrc h_MSPrtSrc,unsigned char _ucGeneratorActivation);
/* 0x0042DE30 */
extern CPA_EXPORT GAM_tdxHandleToWaterStreakEffect fn_hMSPrtSrcGetWaterStreakGenerator(MS_tdxHandleToMSPrtSrc h_MSPrtSrc);

/* 0x0042DB30 */
extern CPA_EXPORT GAM_tdxHandleToFootPathEffect fn_hMSPrtSrcGetFootPath(MS_tdxHandleToMSPrtSrc h_MSPrtSrc);

/* 0x00414D00 */
extern CPA_EXPORT void fn_vMSPrtSrcSetGenerationModeNone(MS_tdxHandleToMSPrtSrc h_MSPrtSrc);
extern CPA_EXPORT void fn_vMSPrtSrcSetGenerationModeContinuous(MS_tdxHandleToMSPrtSrc h_MSPrtSrc);
extern CPA_EXPORT void fn_vMSPrtSrcSetGenerationModeCrenel(MS_tdxHandleToMSPrtSrc h_MSPrtSrc,ACP_tdxIndex _xNb1,ACP_tdxIndex _xNb2);
extern CPA_EXPORT void fn_vMSPrtSrcSetGenerationModeProbability(MS_tdxHandleToMSPrtSrc h_MSPrtSrc,MTH_tdxReal _xProbability);

extern CPA_EXPORT void fn_vMSPrtSrcSetGenerationNumberConstant(MS_tdxHandleToMSPrtSrc h_MSPrtSrc,ACP_tdxIndex _xNumber);
extern CPA_EXPORT void fn_vMSPrtSrcSetGenerationNumberProbabilist(MS_tdxHandleToMSPrtSrc h_MSPrtSrc,ACP_tdxIndex _xMin,ACP_tdxIndex _xMax);

extern CPA_EXPORT void fn_vMSPrtSrcSetParticlesInfiniteLifeTime(MS_tdxHandleToMSPrtSrc h_MSPrtSrc);
extern CPA_EXPORT void fn_vMSPrtSrcSetParticlesConstantLifeTime(MS_tdxHandleToMSPrtSrc h_MSPrtSrc,MTH_tdxReal _xLifeTime);
extern CPA_EXPORT void fn_vMSPrtSrcSetParticlesProbabilistLifeTime(MS_tdxHandleToMSPrtSrc h_MSPrtSrc,MTH_tdxReal _xMinTime,MTH_tdxReal _xMaxTime);

/* 0x004149A0 */
extern CPA_EXPORT void fn_vMSPrtSrcSourceGenerateParticles(struct HIE_tdstSuperObject_ * _hCharacter);
extern CPA_EXPORT void fn_vMSPrtSrcInitMinMaxPoints(MS_tdxHandleToMSPrtSrc h_MSPrtSrc);
extern CPA_EXPORT void fn_vMSPrtSrcUpdateLinkedEnvironment(struct HIE_tdstSuperObject_ * _hCharacter,MS_tdxHandleToMSPrtSrc h_MSPrtSrc);

/* 0x00414E70 */
void __cdecl GAM_PC_fn_vMSPrtSrcSetParticuleRate(float xRate);

#endif
