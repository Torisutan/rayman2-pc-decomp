#ifndef A3X_MEM_H
#define A3X_MEM_H

#include "GAM/PlayAnim/Interpol/a3x_glob.h"
#include "GAM/STRUCTUR/Anim_s.h"

enum
{	eStackA3dGENERAL,
	eStackVertexes,
	eStackQuaternions,
	eStackHierarchies,
	eStackNTTO,
	eStackOnlyFrames,
	eStackChannels,
	eStackFrames,
	eStackFramesKF,
	eStackKeyFrames,
	eStackEvents,
	eStackMorphData,

	eStackNbMax
};

#define	M_v_ResetOneStack( uwNumStack )												\
	tdstStacks[ (uwNumStack) ].ulPosAlloc=											\
		tdstStacks[ (uwNumStack) ].ulStackPos=										\
		tdstStacks[ (uwNumStack) ].ulResetPos

extern	tdstStackInfos				tdstStacks[];

extern	tdstA3dGENERAL				*p_stA3dGENERAL;
extern	tdxVector3					*p_a3_xVectors;
extern	tdxSShortQuater4			*p_a4_xQuaternions;
extern	tdstHierarchy				*p_stHierarchies;
extern	tdstNTTO					*p_stNTTO;
extern	tdstOnlyFrame				*p_stOnlyFrames;
extern	tdstChannel					*p_stChannels;
extern	tdstFrame					*p_stFrames;
extern	tdstFrameKF					*p_stFramesKF;
extern	tdstKeyFrame				*p_stKeyFrames;
extern	tdstEvent					*p_stEvents;
extern	tdstMorphData				*p_stMorphData;

#ifndef A3X_MEM_C

extern void fn_v_UnclearPreviousLoadedAnims( void );	/* 0x004067D0 */

extern void fn_v_ClearLoadedAnims(unsigned char ucClearAll);	/* 0x004067F0 */

extern void fn_v_InitInterpol( void );	/* 0x00406820 */

/* 0x004A7104 */
extern unsigned long GAM_g_ulSkipStackAlloc;

#endif

#endif
