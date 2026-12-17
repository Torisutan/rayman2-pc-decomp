#define D_SectInfo_StructureDefine
#include "GAM/GAM_types.h"
#include "SCT/Sector.h"
#include "GAM/Actions/SectInfo.h"
#include "HIE/HIE_types.h"
#include "HIE/HieSpObj.h"
#include "GAM/GAM_globals.h"
#include "GAM/Specif/PC_SaveSlot.h"

#ifndef CHEAT_CODE_DELTA_TIME
	 #define	CHEAT_CODE_DELTA_TIME	1
#endif
#ifndef PRF_C_lMaxNbCheatCodeVariable
	 #define	PRF_C_lMaxNbCheatCodeVariable 3
#endif

	extern	BOOL a_lCheatCodeVariable[PRF_C_lMaxNbCheatCodeVariable];
	extern	void (*a_p_fnCheatCodeFonction[PRF_C_lMaxNbCheatCodeVariable])(void);

#if defined(RAYMAN2_USER_FOLDER)
#include "GAM/GAM_userdir.h"
#endif
#include "ERM/CpaError.h"
#include "TMR/TMR.h"
#include "GLI/Camera.h"

#include <stdlib.h>
#include <string.h>
#include "GAM/Specif/PC_DrawLock.h"
#include "AI/CAM_Tool.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"

#include "TMR/TimerPrv.h"

#include "GAM/PlayAnim.h"

#include "AI/AI_globals.h"
#include "AI/AI_Proto.h"
#define GAM_M_h_StdCamCaracter (g_stEngineStructure.h_StdCamCaracter)
#include "GAM/Objinit.h"
#include "MEC/MecBase.h"
#include "GAM/Actions/cineinfo.h"
#include "SAI/SAI.h"
#include "FIL/File.h"
#include "MMG/SNA_reloc.h"
#include "GLI/GLI_globals.h"
#include "GLD/Specif/DevVpt.h"
#include "GLI/GLD.h"
#include "GLD/GLD_Pub.h"
#include "GLI/misc_trivial.h"
#include "GEO/GeoMem.h"
#include "GAM/ZeMem.h"
#include "SAI/Sai_main.h"
#include "MMG/MMG_globals.h"
#include "GLI/Init_Gli.h"
#include "GAM/Basic.h"
#include "FIL/Specif/PC_Ini.h"
#include "FIL/Specif/PC_Ini.h"
#include "GAM/Actions/MSPrtSrc.h"
void fn_vFirstInitEngineClock(void)
{

    unsigned long ulTimerFreq;

    TMR_fn_wInitLibrary();                  /* 0x0045DDC0 */
    GAM_g_sTimerHandle = TMR_fn_wCreateTimer(1);     /* 0x0045DE70 */
    ulTimerFreq        = fn_ulTimerTickPerSecond(1); /* 0x0045E8A0 */
    GAM_g_ulTimerScale = ulTimerFreq / 1000;
}
#include "GLI/GLI_globals.h"

/* 0x00409c80 */
void __cdecl fn_vInitFrameLenght(void)
{
    MTH_tdxReal xTicks;

    xTicks = (MTH_tdxReal)(unsigned long)GLI_PC_g_lTickBudget;   /* 0x004a7218 */
    GAM_g_xFrameLength = xTicks / (MTH_tdxReal)fn_ulTimerTickPerSecond(1);   /* 0x0045e8a0 */
}

unsigned long fn_ulDetermineUsefulDT(void)
{
    float xFM;
    long  lDT;
    long  lFrames;
    long  lMax;

    xFM = GAM_g_xFrameLength * 1000.0f;
    lDT = (long)GAM_g_ulDeltaTimerCount;
    if ((float)lDT < xFM)
    {
        lDT = (long)xFM;
    }
    else
    {
        lMax = (long)(xFM * 8.0f);
        if (lDT > lMax)
            lDT = lMax;
    }

    lFrames = (long)(((float)lDT * 0.001f / GAM_g_xFrameLength) - (-0.5f));
    return (unsigned long)(long)((float)lFrames * xFM);
}

void fn_vStartEngineClock(void)
{
    stTimerCount stCurrent;
    unsigned long i;

    TMR_fn_wResetTimer(GAM_g_sTimerHandle);
    TMR_fn_wStartTimer(GAM_g_sTimerHandle);
    TMR_fn_wReadTimer(GAM_g_sTimerHandle, &stCurrent);

    GAM_g_ulCurrentTimerCountLow  = stCurrent.m_ulLowPart;
    GAM_g_ulCurrentTimerCountHigh = stCurrent.m_ulHighPart;
    g_stEngineStructure.stEngineTimer.ulCurrentTimerCount = stCurrent.m_ulLowPart / GAM_g_ulTimerScale;
    GAM_g_ulUsefulDeltaTime = fn_ulDetermineUsefulDT();

    GAM_g_ulEngineTrameNumber = 1;
    GAM_g_a_ulCounter[0] = 1;
    for (i = 1; i < C_NumberOfCounter; i++)
        GAM_g_a_ulCounter[i] = 0;
}

void fn_vStopEngineClock(void)
{
    TMR_fn_wStopTimer(GAM_g_sTimerHandle);
}

void fn_vActualizeEngineClock(void)
{
    stTimerCount stCurrentTimerCount;
    unsigned long i;

    g_stEngineStructure.stEngineTimer.ulTrameNumber++;

    if (a_lCheatCodeVariable[CHEAT_CODE_DELTA_TIME])
    {
        (*a_p_fnCheatCodeFonction[CHEAT_CODE_DELTA_TIME])();
    }

    TMR_fn_wReadTimer(GAM_g_sTimerHandle, &stCurrentTimerCount);

    GAM_g_ulDeltaTimerCount =
        ((stCurrentTimerCount.m_ulHighPart == GAM_g_ulCurrentTimerCountHigh)
             ? (stCurrentTimerCount.m_ulLowPart - GAM_g_ulCurrentTimerCountLow)
             : ((stCurrentTimerCount.m_ulLowPart > GAM_g_ulCurrentTimerCountLow)
                    ? (stCurrentTimerCount.m_ulLowPart - GAM_g_ulCurrentTimerCountLow)
                    : (stCurrentTimerCount.m_ulLowPart - GAM_g_ulCurrentTimerCountLow)))
        / GAM_g_ulTimerScale;

    GAM_g_ulCurrentTimerCountLow  = stCurrentTimerCount.m_ulLowPart;
    GAM_g_ulCurrentTimerCountHigh = stCurrentTimerCount.m_ulHighPart;

    GAM_g_ulAccumulatedTime += GAM_g_ulDeltaTimerCount;

    GAM_g_ulUsefulDeltaTime = fn_ulDetermineUsefulDT();

    for (i = 2; i < C_NumberOfCounter; i++)
    {
        if (GAM_g_a_ulCounter[i] == i - 1)
            GAM_g_a_ulCounter[i] = 0;
        else
            GAM_g_a_ulCounter[i]++;
    }
}

void fn_vSaveEngineClock(void)
{
    stTimerCount stCurrent;
    unsigned long ulDelta;

    TMR_fn_wReadTimer(GAM_g_sTimerHandle, &stCurrent);

    ulDelta = (stCurrent.m_ulHighPart == GAM_g_ulCurrentTimerCountHigh)
              ? (stCurrent.m_ulLowPart - GAM_g_ulCurrentTimerCountLow)
              : ((stCurrent.m_ulLowPart > GAM_g_ulCurrentTimerCountLow)
                     ? (stCurrent.m_ulLowPart - GAM_g_ulCurrentTimerCountLow)
                     : (stCurrent.m_ulLowPart - GAM_g_ulCurrentTimerCountLow));
    GAM_g_ulPauseTimeLow  = stCurrent.m_ulLowPart;
    GAM_g_ulPauseTimeHigh = stCurrent.m_ulHighPart;
    GAM_g_ulPauseTimeAccumulated = ulDelta / GAM_g_ulTimerScale + GAM_g_ulAccumulatedTime;
}

void fn_vLoadEngineClock(void)
{
    GAM_g_ulCurrentTimerCountLow  = GAM_g_ulPauseTimeLow;
    GAM_g_ulCurrentTimerCountHigh = GAM_g_ulPauseTimeHigh;
    GAM_g_ulAccumulatedTime       = GAM_g_ulPauseTimeAccumulated;

    TMR_fn_wSetTimerValue(GAM_g_sTimerHandle,
                          (stTimerCount *)&GAM_g_ulCurrentTimerCountLow);
    TMR_fn_wStartTimer(GAM_g_sTimerHandle);
}
