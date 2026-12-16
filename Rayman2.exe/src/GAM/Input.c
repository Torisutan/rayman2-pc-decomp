#include "AI/AI_types.h"
#include "AI/AI_globals.h"

#include <stdlib.h>

static const float AI_PC_C_xPadScale = (float)(1.0 / RAND_MAX);   /* 0x0049C32C */

void __cdecl fnInvertPad(void)
{
    AI_PAD_lCurXValue = -AI_PAD_lCurXValue;
    AI_PAD_lCurYValue = -AI_PAD_lCurYValue;
}

void __cdecl fnRandomPad(void)
{
    double Test;

    Test = (double)(rand() * 2) * AI_PC_C_xPadScale;
    AI_PAD_lCurXValue *= Test;
    AI_PAD_lCurYValue *= Test;
}
#include "TMR/TMR.h"
#include "GAM/GAM_types.h"
#include "GAM/PlayAnim.h"

void GAM_PC_fn_vRewindEngineClock(void)
{
    unsigned long ulDelta;
    stTimerCount  stNow;

    TMR_fn_wReadTimer(GAM_g_sTimerHandle, &stNow);

    ulDelta = (stNow.m_ulHighPart == GAM_g_ulCurrentTimerCountHigh)
              ? (stNow.m_ulLowPart - GAM_g_ulCurrentTimerCountLow)
              : (stNow.m_ulLowPart - GAM_g_ulCurrentTimerCountLow);
    if (GAM_g_ulCurrentTimerCountLow >= ulDelta)
    {
        GAM_g_ulCurrentTimerCountLow = GAM_g_ulCurrentTimerCountLow - ulDelta;
    }
    else
    {
        GAM_g_ulCurrentTimerCountLow  = GAM_g_ulCurrentTimerCountLow - ulDelta;
        GAM_g_ulCurrentTimerCountHigh = GAM_g_ulCurrentTimerCountHigh - 1;
    }
}
#include "IPT/IPT.h"
#include "GAM/GAM_types.h"
#include "GAM/PlayAnim/PlayEvts.h"

/* 0x00413860 */
void __cdecl fn_vAnalyse3DOSSpecialInputActions(void)
{

    unsigned char bSnapShot = ((unsigned char)IPT_fn_bIsJustValidated(IPT_g_hEngineMonitoredEntry) == IPT_C_TRUE);

    if (bSnapShot)
    {
        fn_vSaveEngineClock();
        fn_vGetAndSaveSnapShotOfScreenAsBMP();
        fn_vLoadEngineClock();
    }
}
#include "GAM/GAM_types.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "GAM/Input.h"

void __cdecl fn_vEngineReadInput(void)
{
	if (g_stEngineStructure.eInputMode==IM_Normal)
	{
		IPT_fn_vReadInput();
		fn_vAnalyse3DOSSpecialInputActions();

	}
}

#include "GAM/Specif/PC_EngineClock.h"
/* 0x0049F9EC */
void (*GAM_PC_g_pfn_ActualizeClockHook)(void) = GAM_PC_fn_vRewindEngineClock;

/* 0x0049F9F0 */
void (__cdecl *AI_PC_g_a2_pfnPadCheat[2])(void) =
{
    fnInvertPad,
    fnRandomPad
};
