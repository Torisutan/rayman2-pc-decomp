#include "GAM/GAM_types.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "MMG/MMG_alloc.h"
#include "GEO/GEO_globals.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include <stdio.h>
#include <string.h>

/* 0x00500274 */
tdstFrameKF     *p_stFramesKF;
tdxSShortQuater4 *p_a4_xQuaternions;
tdstA3dGENERAL  *p_stA3dGENERAL;
tdstChannel  *p_stChannels;
tdstFrame    *p_stFrames;
tdstHierarchy   *p_stHierarchies;
tdstOnlyFrame   *p_stOnlyFrames;
tdxVector3      *p_a3_xVectors;
tdstNTTO        *p_stNTTO;
tdstKeyFrame    *p_stKeyFrames;

tdstStackInfos	tdstStacks[eStackNbMax]=
{
	{	0,	0,	0, 0 },
	{	0,	0,	0, 0 },
	{	0,	0,	0, 0 },
	{	0,	0,	0, 0 },
	{	0,	0,	0, 0 },
	{	0,	0,	0, 0 },
	{	0,	0,	0, 0 },
	{	0,	0,	0, 0 },
	{	0,	0,	0, 0 },
	{	0,	0,	0, 0 },
	{	0,	0,	0, 0 },
	{	0,	0,	0, 0 }
};
/* 0x500288 */
tdstMorphData  *p_stMorphData;
tdstEvent      *p_stEvents;

#define GAM_g_ucMmgModuleId       g_ucGEOModuleId        /* 0x0049fbbc */
#define GAM_g_ucMmgMode           g_ucGEOMMemMallocMode  /* 0x0049fbc0 */
#define GAM_g_bDynamicAllocation  GEO_g_bDynamicAllocation  /* 0x00501524 */

/* 0x4a7104 */
unsigned long GAM_g_ulSkipStackAlloc;

#include "GEO/GeoMem.h"

/* 0x0049F654 */
static const char GAM_AS_szStackSizeErr[] =
    "To Load Animation All stacks must be sized, correct Game.dsc for stack %d";

#include "GAM/PlayAnim/Interpol/a3x_int.h"

void fn_v_UnclearPreviousLoadedAnims( void )
{
    unsigned short uwNumStack;

    for (uwNumStack = 0; uwNumStack < eStackNbMax; uwNumStack++)
        tdstStacks[uwNumStack].ulResetPos = tdstStacks[uwNumStack].ulStackPos;
}

/* 0x004067F0 */
void fn_v_ClearLoadedAnims(unsigned char ucClearAll)
{
    unsigned short uwNumStack;

    for (uwNumStack = 0; uwNumStack < eStackNbMax; uwNumStack++)
    {
        if (ucClearAll)
            tdstStacks[uwNumStack].ulResetPos = 0;
        M_v_ResetOneStack(uwNumStack);
    }
}
void fn_v_InitInterpol(void)
{

    unsigned char  ucSavedMode;
    int            iStack;
    unsigned long *pulCount;
    int            iRemaining;

    char szMsg[52];

    if (GAM_g_ulSkipStackAlloc != 0 || SNA_PC_fn_ucGetLoadType() == 1)
        goto build_sine_table;

    ucSavedMode = GAM_g_ucMmgMode;
    GEO_xSelectMemoryChannel(1);

    iStack     = 0;
    pulCount   = &tdstStacks[eStackA3dGENERAL].ulMaxPos;
    iRemaining = 12;
    do {
        if (*pulCount == 0) {
            sprintf(szMsg, (char *)GAM_AS_szStackSizeErr, iStack);
            Erm_M_UpdateLastError(Game, C_ucErmDefaultChannel, E_uwGameErrorWhileLoadingAnimation, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, szMsg);
        }
        iStack++;
        pulCount += sizeof(tdstStackInfos) / sizeof(unsigned long);
        iRemaining--;
    } while (iRemaining != 0);

    GEO_M_CPAMalloc(p_stA3dGENERAL, tdstA3dGENERAL *, tdstStacks[eStackA3dGENERAL].ulMaxPos * sizeof(tdstA3dGENERAL), E_uwGEONotEnoughtMemory);
    GEO_M_CPAMalloc(p_a3_xVectors, tdxVector3 *, tdstStacks[eStackVertexes].ulMaxPos * sizeof(tdxVector3), E_uwGEONotEnoughtMemory);
    GEO_M_CPAMalloc(p_a4_xQuaternions, tdxSShortQuater4 *, tdstStacks[eStackQuaternions].ulMaxPos * sizeof(tdxSShortQuater4), E_uwGEONotEnoughtMemory);
    GEO_M_CPAMalloc(p_stHierarchies, tdstHierarchy *, tdstStacks[eStackHierarchies].ulMaxPos * sizeof(tdstHierarchy), E_uwGEONotEnoughtMemory);
    GEO_M_CPAMalloc(p_stNTTO, tdstNTTO *, tdstStacks[eStackNTTO].ulMaxPos * sizeof(tdstNTTO), E_uwGEONotEnoughtMemory);
    GEO_M_CPAMalloc(p_stOnlyFrames, tdstOnlyFrame *, tdstStacks[eStackOnlyFrames].ulMaxPos * sizeof(tdstOnlyFrame), E_uwGEONotEnoughtMemory);
    GEO_M_CPAMalloc(p_stChannels, tdstChannel *, tdstStacks[eStackChannels].ulMaxPos * sizeof(tdstChannel), E_uwGEONotEnoughtMemory);
    GEO_M_CPAMalloc(p_stFrames, tdstFrame *, tdstStacks[eStackFrames].ulMaxPos * sizeof(tdstFrame), E_uwGEONotEnoughtMemory);
    GEO_M_CPAMalloc(p_stFramesKF, tdstFrameKF *, tdstStacks[eStackFramesKF].ulMaxPos * sizeof(tdstFrameKF), E_uwGEONotEnoughtMemory);
    GEO_M_CPAMalloc(p_stKeyFrames, tdstKeyFrame *, tdstStacks[eStackKeyFrames].ulMaxPos * sizeof(tdstKeyFrame), E_uwGEONotEnoughtMemory);
    GEO_M_CPAMalloc(p_stEvents, tdstEvent *, tdstStacks[eStackEvents].ulMaxPos * sizeof(tdstEvent), E_uwGEONotEnoughtMemory);
    GEO_M_CPAMalloc(p_stMorphData, tdstMorphData *, tdstStacks[eStackMorphData].ulMaxPos * sizeof(tdstMorphData), E_uwGEONotEnoughtMemory);

    GEO_xSelectMemoryChannel(ucSavedMode);

build_sine_table:
    fn_v_InitSinTab();
}
