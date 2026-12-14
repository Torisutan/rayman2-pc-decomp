#include <stdio.h>
#include <string.h>
#include "AI/AI_globals.h"
#include "MMG/SNA_reloc.h"
#include "MMG/MMG_globals.h"
#include "AI/AI_types.h"
#include "GAM/GAM_globals.h"
#include "GAM/GamOpt.h"
#include "GAM/ZeMem.h"
#include "GAM/ObjType.h"
#include "GAM/GameEng.h"
#include "GAM/GAM_PC_session.h"
#include "MGT/MGT_globals.h"
#include "GAM/GAM_types.h"

#include "GAM/TextFrmt.h"
#include "GMT/GMT_types.h"
#include "GAM/ErrGame.h"
#include "GAM/Macros.h"
#include "ERM/CpaError.h"

#include "GAM/GAM_pc.h"

#include "HIE/HIE_types.h"

#include "POS/POS_types.h"
#include "GAM/PlayAnim.h"
#include "SAI/SAI.h"
#include "GLI/Init_Gli.h"
#include "GLI/watrplan.h"
#include "GLI/light.h"
#include "GLI/Camera.h"
#include "FON/fonfont.h"

#include "AGO/AGO_pub.h"
#include "FIL/File.h"
#include "GAM/Always.h"
#include "SND/sndtype.h"
#include "SND/sndfile.h"
#include "GAM/Clock.h"

/* 0x0049F8D4 */
unsigned char GAM_PC_g_ucMode6SaveFlag = 1;

static unsigned int gam_lcg_step(unsigned int seed)
{
    unsigned int s    = seed ^ 0x75bd924u;
    unsigned int next = s * 0x41a7u + (unsigned int)((int)s / 0x1f31d * -0x7fffffff);
    if ((int)next < 0)
        next += 0x7fffffffu;
    return next;
}

#include "SND/SND.h"

#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "IPT/IPT_Str.h"

#include "GLI/misc_trivial.h"

#define GAM_g_stMainCharacterPosition (g_stEngineStructure.stMainCharacterPosition)
#define GAM_g_stMainCameraPosition    (g_stEngineStructure.stMainCameraPosition)

#include "MTH/MTH_fopt.h"
#include "GLI/ui_state.h"
#include "SND/sound3D.h"
#include "SND/sndldbin.h"

#include "GLI/GLI_Defn.h"

#include "GAM/STRUCTUR/Engmode.h"

#define GAM_g_h_StdCamCaracter (g_stEngineStructure.h_StdCamCaracter)

#include "IPT/IPT_Main.h"
#include "GAM/Micros.h"

#include "GLI/GLD.h"
#include "MOR/MOR.h"
#include "MGT/MGTProto.h"

#include "GEO/GeoMem.h"

#include "IPT/IPT_globals.h"
#define GAM_PC_a_hINODevice   (IPT_g_hInputStructure.a_hINODevice)
#define GAM_PC_C_lNbINODevice IPT_E_NumberOfDeviceEvent

#include "INO/INO.h"

#include "GLI/CdFileLoader.h"
#include "GAM/Family.h"
#include "FON/FonPub.h"

#include "GAM/GamSave.h"

#include "GAM/Input.h"

/* 0x0049F374 */
static void fn_vEmptyFunction(void) {}

void (*p_fn_vReadInput)()  = fn_vEngineReadInput;
void (*p_fn_vNetEngine)()  = fn_vEmptyFunction;
void (*p_fn_vEngine)()     = fn_vEmptyFunction;
void (*p_fn_vDisplayAll)() = fn_vEmptyFunction;

/* 0x4046C0 */
unsigned char GAM_fn_bIsStoppingProgram(void)
{
    unsigned char ucReturn = 0;

    if (g_stEngineStructure.eEngineMode == EM_ModeStoppingProgram)
        ucReturn = 1;

    return ucReturn;
}

/* 0x005116ec */
unsigned char GAM_fn_bIsDesInitMode(void)
{
    unsigned char ucReturn = 0;

    if (g_stEngineStructure.eEngineMode == EM_ModeStoppingProgram ||
        g_stEngineStructure.eEngineMode == EM_ModeChangeLevel ||
        g_stEngineStructure.eEngineMode == EM_ModePlayerDead ||
        SNA_PC_fn_ucGetLoadType() == 2)
        ucReturn = 1;

    return ucReturn;
}

void fn_vChooseTheGoodInit(void)
{

    /* 0x402710 */
    unsigned int   uVar;

    switch (g_stEngineStructure.eEngineMode)
    {
    case EM_ModeStartingProgram:
        fn_vFirstInitEngine();          /* 0x00403430 */
        fn_vFreeNextLevelName();
        fn_vChangeEngineMode(EM_ModeEnterGame);

    case EM_ModeEnterGame:

        {
        unsigned char ucRNGCount = g_stEngineStructure.ucNumberOfLevels;

        if (ucRNGCount == 0)
        {
            SNA_g_ucNextRelocationTableToLoad = 0;
        }
        else
        {
            MMG_g_ulLCGState = gam_lcg_step(MMG_g_ulLCGState);
            SNA_g_ucNextRelocationTableToLoad = (unsigned char)(MMG_g_ulLCGState % ucRNGCount);
        }
        uVar = gam_lcg_step(MMG_g_ulLCGState);
        SNA_PC_g_ucNextRelocationTableKind = (unsigned char)(uVar % 3);
        MMG_g_ulLCGState = gam_lcg_step(uVar);
        SNA_g_ulTableIndex = 0;
        GAM_PC_g_ucAlwaysSpawnCounter = (unsigned char)(MMG_g_ulLCGState % 0x14);

        GAM_fn_vActualizeAllGameViewportSize();
        fn_vInitGameLoop();                      /* 0x004030c0 */
        p_fn_vEngine     = fn_vEngine;       /* 0x0049F37C */
        p_fn_vDisplayAll = fn_vDisplayAll;       /* 0x0049F380 */
        fn_vChangeEngineMode(EM_ModePlaying);
        fn_vValidateAllOption();
        fn_vFreeNextLevelName();
        if (SNA_PC_fn_ucGetLoadType() == 2)
            fn_vChangeEngineMode(EM_ModeStoppingProgram);
        fn_vStartEngineClock();
        return;
        }

    case EM_ModeEnterLevel:
        GAM_fn_vActualizeAllGameViewportSize();
        p_fn_vEngine     = fn_vEngine;       /* 0x0049F37C */
        p_fn_vDisplayAll = fn_vDisplayAll;       /* 0x0049F380 */
        fn_vInitLevelLoop();                     /* 0x403730 */
        fn_vChangeEngineMode(EM_ModePlaying);
        fn_vValidateAllOption();
        return;

    case EM_ModeDeadLoop:
        fn_vInitDeadLoop();             /* 0x00403150 */
        fn_vValidateAllOption();
        fn_vChangeEngineMode(EM_ModePlaying);
        return;

    default:
        Erm_fn_ClearLastError(0);
        Erm_M_UpdateLastError(Game, C_ucErmDefaultChannel, E_uwGameChooseTheGoodInitInvalidMode, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        return;
    }
}

/* 0x00404940 */
void fn_vChooseTheGoodDesInit(void)
{
    /* 0x402710 */
    switch (g_stEngineStructure.eEngineMode)
    {
    case EM_ModeStoppingProgram:
        fn_vDesInitLevelLoop();         /* 0x004044a0 */
        fn_vLastDesinitEngine();            /* 0x00403060 */
        return;

    case EM_ModeChangeLevel:

        if (GAM_PC_g_ucMode6SaveFlag != 0)
        {
            fn_bPlayerSaveGameAll();                 /* 0x00410360 */
            fn_bLevelSaveGameAll();                 /* 0x004103a0 */
        }
        else
        {
            GAM_PC_g_ucMode6SaveFlag = 1;
        }
        fn_vDesInitLevelLoop();         /* 0x004044a0 */
        fn_vSetLevelName(fn_p_szGetNextLevelName());
        fn_vChangeEngineMode(EM_ModeEnterLevel);
        return;

    case EM_ModePlayerDead:
        fn_vDesInitDeadLoop();          /* 0x00403280 */
        fn_vChangeEngineMode(EM_ModeDeadLoop);
        return;

    default:
        M_GameFatalError(E_uwGameChooseTheGoodDesinitInvalidMode);
        return;
    }
}

void fn_vOneTrame(void)
{

    g_stEngineStructure.hGLDDevice   = (short)fn_hGetGLDDevice(0);
    g_stEngineStructure.hGLDViewport = (short)fn_hGetGLDViewport(0);
    g_stEngineStructure.hDrawSem     = fn_hGetDrawSemaphore();

    p_fn_vNetEngine();
    if (GAM_fn_bIsStoppingProgram())
        return;
    p_fn_vEngine();
    if (g_stEngineStructure.eEngineMode == EM_ModeStoppingProgram)
        return;
    p_fn_vDisplayAll();
    p_fn_vReadInput();
}
