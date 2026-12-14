#define D_SectInfo_StructureDefine
#include "GAM/GAM_types.h"
#include "SCT/Sector.h"
#include "GAM/Actions/SectInfo.h"
#include "HIE/HIE_types.h"
#include "HIE/HieSpObj.h"
#include "GAM/GAM_globals.h"
#include "GAM/GAM_pc.h"
#if defined(RAYMAN2_USER_FOLDER)
#include "GAM/GAM_userdir.h"
#endif
#include "ERM/CpaError.h"
#include "TMR/TMR.h"
#include "GLI/Camera.h"

#include <stdlib.h>
#include <string.h>
#include "GAM/GAM_PC_DrawLock.h"
#include "AI/CAM_Tool.h"
#include "ERM/CpaError.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"

#include "TMR/TimerPrv.h"

/* 0x0049F9EC */
void (*GAM_PC_g_pfn_ActualizeClockHook)(void) = GAM_PC_fn_vRewindEngineClock;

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
#  define GLILOAD_ERR_MSG    "Graphics Dll not found, run install"  /* 0x0049f3c8 */
#  define GLILOAD_ERR_TITLE  "Setup problem"                        /* 0x0049f3ec */
#define GAM_PC_M_vNop8 \
    __asm _emit 0x90 __asm _emit 0x90 __asm _emit 0x90 __asm _emit 0x90 \
    __asm _emit 0x90 __asm _emit 0x90 __asm _emit 0x90 __asm _emit 0x90
#include "GLI/Init_Gli.h"
#include "GAM/Basic.h"
#include "FIL/FIL_pc.h"
#  define GLI_PC_UBIINI_NAME  "\\Ubi.ini"
#include "FIL/FIL_pc.h"
#  define UBIINI_FILE        "\\Ubi.ini"        /* 0x0049f40c */
#  define UBIINI_SEC_GLI     "Rayman2"          /* 0x0049f2f0 */
#  define UBIINI_K_DLLFILE   "GLI_DllFile"      /* 0x0049f4ac */
#  define UBIINI_EMPTY       ""                 /* 0x004a6abc */
#  define UBIINI_K_DLL       "GLI_Dll"          /* 0x0049f4a4 */
#  define UBIINI_K_DRIVER    "GLI_Driver"       /* 0x0049f498 */
#  define UBIINI_K_DEVICE    "GLI_Device"       /* 0x0049f48c */
#  define UBIINI_K_MODE      "GLI_Mode"         /* 0x0049f480 */
#  define UBIINI_K_TEXMEM    "TexturesMem"      /* 0x0049f470 */
#  define UBIINI_D_AGP       "Agp"              /* 0x0049f47c */
#  define UBIINI_SEC_GAME    "RAYMAN2"          /* 0x0049f310 */
#  define UBIINI_K_PARTRATE  "ParticuleRate"    /* 0x0049f458 */
#  define UBIINI_D_MEDIUM    "Medium"           /* 0x0049f468 */
#  define UBIINI_V_NULL      "Null"             /* 0x0049f450 */
#  define UBIINI_V_LOW       "Low"              /* 0x0049f44c */
#  define UBIINI_V_HIGH      "High"             /* 0x0049f444 */
#  define UBIINI_K_SOUNDHD   "SoundOnHD"        /* 0x0049f434 */
#  define UBIINI_D_ZERO      "0"                /* 0x0049f440 */
#  define UBIINI_K_COMPLETE  "Complete"         /* 0x0049f420 */
#  define UBIINI_D_ONE       "1"                /* 0x0049f42c */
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
    long lTicks = GLI_PC_g_lTickBudget;   /* 0x004a7218 */
    __int64 i64Ticks;
    __int64 i64Tps;
    volatile float fTicksAsFloat;

    i64Ticks = (__int64)(unsigned __int64)(unsigned long)lTicks;
    fTicksAsFloat = (float)i64Ticks;
    i64Tps = (__int64)(unsigned __int64)(unsigned long)fn_ulTimerTickPerSecond(1);   /* 0x0045e8a0 */

    GAM_g_xFrameLength = (float)(fTicksAsFloat / (double)i64Tps);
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
    for (i = 1; i < GAM_C_NumberOfCounter; i++)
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

    if (GAM_PC_g_ulActualizeClockHookGate != 0)
    {
        (*GAM_PC_g_pfn_ActualizeClockHook)();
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

    for (i = 2; i < GAM_C_NumberOfCounter; i++)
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
