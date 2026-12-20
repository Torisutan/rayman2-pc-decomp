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
    g_stEngineStructure.stEngineTimer.sTimerHandle = TMR_fn_wCreateTimer(1);     /* 0x0045DE70 */
    ulTimerFreq        = fn_ulTimerTickPerSecond(1); /* 0x0045E8A0 */
    g_stEngineStructure.stEngineTimer.ulTickPerMS = ulTimerFreq / 1000;
}
#include "GLI/GLI_globals.h"

/* 0x00409c80 */
void __cdecl fn_vInitFrameLenght(void)
{
    MTH_tdxReal xTicks;

    xTicks = (MTH_tdxReal)GLI_g_ulFrameLength;   /* 0x004a7218 */
    g_stEngineStructure.stEngineTimer.xFrameLength = xTicks / (MTH_tdxReal)fn_ulTimerTickPerSecond(1);   /* 0x0045e8a0 */
}

unsigned long fn_ulDetermineUsefulDT(void)
{
    float xFM;
    long  lDT;
    long  lFrames;
    long  lMax;

    xFM = g_stEngineStructure.stEngineTimer.xFrameLength * 1000.0f;
    lDT = (long)g_stEngineStructure.stEngineTimer.ulDeltaTimerCount;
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

    lFrames = (long)(((float)lDT * 0.001f / g_stEngineStructure.stEngineTimer.xFrameLength) - (-0.5f));
    return (unsigned long)(long)((float)lFrames * xFM);
}

void fn_vStartEngineClock(void)
{
    stTimerCount stCurrent;
    unsigned long i;

    TMR_fn_wResetTimer(g_stEngineStructure.stEngineTimer.sTimerHandle);
    TMR_fn_wStartTimer(g_stEngineStructure.stEngineTimer.sTimerHandle);
    TMR_fn_wReadTimer(g_stEngineStructure.stEngineTimer.sTimerHandle, &stCurrent);

    g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart  = stCurrent.m_ulLowPart;
    g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart = stCurrent.m_ulHighPart;
    g_stEngineStructure.stEngineTimer.ulCurrentTimerCount = stCurrent.m_ulLowPart / g_stEngineStructure.stEngineTimer.ulTickPerMS;
    g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime = fn_ulDetermineUsefulDT();

    g_stEngineStructure.stEngineTimer.ulTrameNumber = 1;
    g_stEngineStructure.stEngineTimer.a_ulCounter[0] = 1;
    for (i = 1; i < C_NumberOfCounter; i++)
        g_stEngineStructure.stEngineTimer.a_ulCounter[i] = 0;
}

void fn_vStopEngineClock(void)
{
    TMR_fn_wStopTimer(g_stEngineStructure.stEngineTimer.sTimerHandle);
}

void fn_vActualizeEngineClock(void)
{
    unsigned long i;
    struct _stTimerCount stCurrentTimerCount;
    unsigned long ulDeltaTime;

    g_stEngineStructure.stEngineTimer.ulTrameNumber++;

    if (a_lCheatCodeVariable[CHEAT_CODE_DELTA_TIME])
    {
        (*a_p_fnCheatCodeFonction[CHEAT_CODE_DELTA_TIME])();
    }

    TMR_fn_wReadTimer(g_stEngineStructure.stEngineTimer.sTimerHandle, &stCurrentTimerCount);

    if ( stCurrentTimerCount.m_ulHighPart == g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart )
    {
        ulDeltaTime = stCurrentTimerCount.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
    }
    else
    {
        if ( stCurrentTimerCount.m_ulLowPart >= g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart )
            ulDeltaTime = stCurrentTimerCount.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
        else
        {
            ulDeltaTime = stCurrentTimerCount.m_ulLowPart + (0xffffffff - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart + 1);
        }
    }
    g_stEngineStructure.stEngineTimer.ulDeltaTimerCount = ulDeltaTime / g_stEngineStructure.stEngineTimer.ulTickPerMS;

    g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart  = stCurrentTimerCount.m_ulLowPart;
    g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart = stCurrentTimerCount.m_ulHighPart;

    g_stEngineStructure.stEngineTimer.ulCurrentTimerCount += g_stEngineStructure.stEngineTimer.ulDeltaTimerCount;

    g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime = fn_ulDetermineUsefulDT();

    for (i = 2; i < C_NumberOfCounter; i++)
    {
        if (g_stEngineStructure.stEngineTimer.a_ulCounter[i] == i - 1)
            g_stEngineStructure.stEngineTimer.a_ulCounter[i] = 0;
        else
            g_stEngineStructure.stEngineTimer.a_ulCounter[i]++;
    }
}

void fn_vSaveEngineClock(void)
{
    stTimerCount stCurrent;
    unsigned long ulDelta;

    TMR_fn_wReadTimer(g_stEngineStructure.stEngineTimer.sTimerHandle, &stCurrent);

    if ( stCurrent.m_ulHighPart == g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart )
    {
        ulDelta = stCurrent.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
    }
    else
    {
        if ( stCurrent.m_ulLowPart >= g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart )
            ulDelta = stCurrent.m_ulLowPart - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart;
        else
        {
            ulDelta = stCurrent.m_ulLowPart + (0xffffffff - g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart + 1);
        }
    }
    g_stEngineStructure.stEngineTimer.stPauseTime.m_ulLowPart  = stCurrent.m_ulLowPart;
    g_stEngineStructure.stEngineTimer.stPauseTime.m_ulHighPart = stCurrent.m_ulHighPart;
    g_stEngineStructure.stEngineTimer.ulPauseTime = ulDelta / g_stEngineStructure.stEngineTimer.ulTickPerMS + g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
}

void fn_vLoadEngineClock(void)
{
    g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulLowPart  = g_stEngineStructure.stEngineTimer.stPauseTime.m_ulLowPart;
    g_stEngineStructure.stEngineTimer.stRealTimeCount.m_ulHighPart = g_stEngineStructure.stEngineTimer.stPauseTime.m_ulHighPart;
    g_stEngineStructure.stEngineTimer.ulCurrentTimerCount       = g_stEngineStructure.stEngineTimer.ulPauseTime;

    TMR_fn_wSetTimerValue(g_stEngineStructure.stEngineTimer.sTimerHandle,
                          &g_stEngineStructure.stEngineTimer.stRealTimeCount);
    TMR_fn_wStartTimer(g_stEngineStructure.stEngineTimer.sTimerHandle);
}
