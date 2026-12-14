#include "GLI/Cache.h"
#include "GLI/GLI_globals.h"
#include "GLI/Init_Gli.h"
#include "GLI/Init_Gli_helpers.h"
#include "GLI/sprite.h"
#include "GLI/Material.h"
#include "GLI/matstack.h"
#include "GLI/watrplan.h"
#include "GAM/GAM_types.h"
#include "GAM/GAM_pc.h"
#include "TMP/Tmp_Ext.h"

#include "GLI/Object.h"
#include "GLI/Proj.h"
#include "GLI/Texture.h"
#include "GLI/cluster3_texture_table.h"
#include "GLI/cpu_timer.h"
#include "ERM/CpaError.h"
#include "GLI/GLD.h"
#include "GLI/Memory.h"
#include "GLI/texture_lifecycle.h"
#include "GLI/devinfo.h"

#include <string.h>
#include "GLI/GLI_pc.h"

#include "SND/SND.h"

/* 0x504840 */
typedef void (__cdecl *pfn_GLI_DRV_xInitDriver_t)(HWND, DWORD, DWORD, DWORD, DWORD);

static pfn_GLI_DRV_xInitDriver_t GLI_DRV_g_xInitDriver;   /* 0x00504840 */

GLI_tdhDriver GLI_g_hDll;

typedef long (__cdecl *pfn_SetCommonData_t)(char const *, void *);

pfn_SetCommonData_t GLI_g_pfn_SetCommonData;

void __cdecl GLD_fn_vBlitStretched16b(long lWDst, long lHDst, unsigned short *pusBufferDst, long lPitch, long lWSrc, long lHSrc, unsigned short *pusBufferSrc);

typedef long (__cdecl *pfn_GetDllInfo_t)(char const *, void *);
typedef long (__cdecl *pfn_SetCommonFct_t)(char const *, void *);

long g_lGliInit = 0;

#include "SND/sound3D.h"

#if defined(WIN32)
extern void (__cdecl *_imp__exit)(int iStatus);
#define exit (*_imp__exit)
#endif

static long GLI_PC_s_bFirstInitPending = 1;   /* 0x0049FD0C */

#define GLI_K_xRefreshRateMin  (40.0f)
#define GLI_K_xRefreshRateMax  (210.0f)

#include "GLI/GLI_BigGlobals.h"

#include "GLI/Brightness.h"

MTH_tdxReal GLI_g_xBrightness = 0.5f;            /* 0x4A0488 */
static const unsigned long GLI_K_xOneOver100_bits = 0x3C23D70Au;
#define GLI_K_xOneOver100  (*(const float *)&GLI_K_xOneOver100_bits)
#define GLI_K_x100         (100.0f)

void * __cdecl GLI_PC_fn_p_vTmpMallocSlot(uint32_t ulSize);

#include "GLI/Init_Gli_helpers.h"
#include "GLI/GLI_globals.h"
#include "GAM/GAM_types.h"
#include "GAM/GAM_pc.h"
#include "GLI/cpu_timer.h"
#include "GLI/GLD.h"
#include "GLD/GLD_Pub.h"
#include "GLI/Camera.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "FIL/FIL_pc.h"
#if defined(RAYMAN2_USER_FOLDER)
#include "GAM/GAM_userdir.h"
#endif

#include "GLI/sprite.h"

typedef struct GLI_PC_tdstStandardDisplayMode_
{
    unsigned char ucEnabled;
    unsigned char aucPad1[3];
    long          lModeIndex;
} GLI_PC_tdstStandardDisplayMode;

typedef struct GLI_PC_tdstDisplayMode_
{
    unsigned long ulFullScreen;
    unsigned long ulWidth;
    unsigned long ulHeight;
    unsigned long ulBpp;
} GLI_PC_tdstDisplayMode;

static long          GLI_PC_g_lCurrentModeIndex;
static GLI_PC_tdstStandardDisplayMode GLI_PC_a_stStandardDisplayMode[3];   /* 0x00504300 */

static GLI_PC_tdstDisplayMode GLI_PC_a_stDisplayMode[36];   /* 0x00504320 */

/* 0x004A0484 */
static long GLI_PC_gs_lDeferredModeSentinel = -1;

#include "ACP/ACP_types.h"
#include "GLI/VisuS_st.h"

#  define GLI_PC_UBIINI_NAME  "\\Ubi.ini"

static const char GLI_PC_C_szDllFmt[]         = "dll/%s%s.dll";
static const char GLI_PC_C_szDllSuffix[]      = "vf";
static const char GLI_PC_C_szErrTitle[]       = "%s setup error";
static const char GLI_PC_C_szErrBodyProblem[] =
    "Display initialisation error : problem during resolutions enumeration."
    "\n\nDriver : %s\nDevice : %s\n\nPlease run install.";
static const char GLI_PC_C_szErrBodyCould[]   =
    "Display initialisation error : could not find any resolution."
    "\n\nDriver : %s\nDevice : %s\n\nPlease run install.";

#include "ERM/CpaError.h"

#include "GLI/Init_Gli.h"
#include "GLI/texture_lifecycle.h"
#include "GLD/GLD_Pub.h"
#include "MMG/SNA_reloc.h"
void          __cdecl GLI_PC_fn_vLoadTexGlobalsTail(void);     /* 0x00423640 */
void          __cdecl GLI_PC_fn_vLoadTexGlobalsFull(void);     /* 0x004237f0 */

void __cdecl GLI_FatalExitOrSleep(void)
{

    if (GAM_PC_g_hEngineThread != INVALID_HANDLE_VALUE) {
        if (GLI_xIsGliInit() != 0) {
            GLI_vCloseGli();
        }
        SND_fn_vReleaseDriverSound();
        GAM_PC_fn_vPostWindowCmd(1);             /* 0x00401650 */
        SetEvent(GAM_PC_g_hEngineEventIsDead);
        Sleep(INFINITE);
        return;
    }
    exit(-2);
}

void __cdecl GLI_xInitGli(void)
{

    g_lGliInit = 0;

    if (GLI_PC_s_bFirstInitPending != 0) {
        GLI_PC_s_bFirstInitPending = 0;

        GLI_BIG_GLOBALS = (struct GLI_tdstInternalGlobalValuesFor3dEngine_ *)TMP_fnp_vMalloc(sizeof(struct GLI_tdstInternalGlobalValuesFor3dEngine_));   /* 0x0045dc60 */

        GLI_BIG_GLOBALS->GLD_RenderingCounter   = -1;
        GLI_BIG_GLOBALS->p_stActiveFog          = 0;
        GLI_BIG_GLOBALS->p_stLastComputedFog    = 0;
        GLI_BIG_GLOBALS->xFogIsOn               = 0;
        GLI_BIG_GLOBALS->lAMirrorIsDetected     = 0;
        GLI_BIG_GLOBALS->bDrawMirrorSymetric    = 0;
        GLI_BIG_GLOBALS->lDisplayMenuIsDetected = 0;
        GLI_BIG_GLOBALS->xGlobalAlpha           = 0.0f;

        GLI_g_pfn_SetCommonData("GliBigGlobals", GLI_BIG_GLOBALS);

        GLI_xCreateMaterial( &gs_hDefaultMaterial );
        GLI_PC_fn_vEmptyTextureCache();
        SND_PrintUsedStaticMemory();
        GLI_vInitWaterplaneModule();
        SND_PrintUsedStaticMemory();
        GLI_vInitLensFlare();
        GLI_xInitMatrixStack();
        SND_PrintUsedStaticMemory();
    }

    GLI_BIG_GLOBALS->p_TheZListe = 0;
    GLI_PC_g_stGliCaps.xRefreshRate = 0.0f;

    GLI_DRV_g_xInitDriver((HWND)GAM_fn_hGetWindowHandle(), GLI_fn_lIsFullScreenMode(),
                          GLI_fn_lDisplayModeWidth(), GLI_fn_lDisplayModeHeight(), GLI_PC_fn_ulDisplayModeBpp());

    if ((GLI_PC_g_stGliCaps.xRefreshRate < GLI_K_xRefreshRateMin) ||
        !(GLI_PC_g_stGliCaps.xRefreshRate < GLI_K_xRefreshRateMax)) {
        long lCapsFlags;
        lCapsFlags = GLI_PC_g_stGliCaps.ulDriverCaps;
        lCapsFlags |= GLI_PC_C_ulDrvCapsRefreshRateDefaulted;
        GLI_PC_g_stGliCaps.xRefreshRate = 60.0f;
        GLI_PC_g_stGliCaps.ulDriverCaps = (tdeDriverCaps)lCapsFlags;
    }

    {
        __int64 i64Ticks = (__int64)(unsigned __int64)fn_ulTimerTickPerSecond(1);
        double  dBudget  = (double)i64Ticks / (double)GLI_PC_g_stGliCaps.xRefreshRate;
        GLI_PC_g_lTickBudget = (long)dBudget;   /* 0x004a7218 */
    }

    fn_vInitFrameLenght();

    g_lGliInit = 1;
}

void __cdecl GLI_vCloseGli(void)
{
    g_lGliInit = 0;
    (*GLI_DRV_vCloseDriver)();
}

long __cdecl GLI_xIsGliInit(void)
{
    return g_lGliInit;
}

/* 0x00421820 */
void __cdecl GLI_vEndofGeometricLoad(void)
{
    if (SNA_PC_g_bSaveLoadFix == 0) {
        GLI_PC_fn_vLoadTexGlobalsTail();
        GLI_vComputeTextures();
    } else {
        GLI_PC_fn_vLoadTexGlobalsFull();
    }
    if (SNA_g_pGptContext != NULL) {
        SNA_PC_vFreeGptTable(SNA_g_pGptContext);
    }
    SNA_g_pGptContext = NULL;
}
#include "GLI/misc_trivial.h"

/* 0x00421860 */
void __cdecl GLI_vSignalCurrentMemoryChannel(unsigned char CurrentChannel)
{
    GLI_PC_fn_vSetCurrentTextureMemoryChannel(CurrentChannel);
}

void __cdecl GLI_vKillMemoryChannel(unsigned char CurrentChannel)
{
    GLI_PC_fn_vUnloadTexturesOfKey(CurrentChannel);
}

long __cdecl GLI_fnl_InitDll(void)
{
    pfn_GetDllInfo_t  pfn_GetDllInfo;
    pfn_SetCommonFct_t pfn_SetCommonFct;

    GLI_g_hDll = GLI_PC_M_hLoadDriver((LPCSTR)GLI_PC_g_szDllFileName);
    if (GLI_g_hDll == NULL)
        return 0;

    pfn_GetDllInfo = (pfn_GetDllInfo_t)GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_lGetDllInfo");
    if (pfn_GetDllInfo == NULL)
        return 0;

    pfn_GetDllInfo("Name",        (void *)GLI_PC_g_szDllInfoScratch);
    if (strcmp((char *)GLI_PC_g_szDllInfoScratch, (char *)GLI_PC_g_szConfiguredDllName) != 0)
        return 0;

    pfn_GetDllInfo("Description", (void *)GLI_PC_g_szDllInfoScratch);
    pfn_GetDllInfo("Version",     (void *)GLI_PC_g_szDllVersion);
    pfn_GetDllInfo("Code",        (void *)GLI_PC_g_szDllCode);

    GLI_g_pfn_SetCommonData = (pfn_SetCommonData_t)GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_lSetCommonData");

    /* 0x005036ac */
    GLI_g_pfn_SetCommonData("GliBigGlobals",           (void *)GLI_BIG_GLOBALS);
    /* 0x00501660 */
    GLI_g_pfn_SetCommonData("TextureMemoryChannels",   (void *)GLI_gs_aDEFTableOfTextureMemoryChannels);
    /* 0x00502680 */
    GLI_g_pfn_SetCommonData("TextureAlreadyRead",      (void *)GLI_gs_aDEFTableOfTextureAlreadyRead);
    /* 0x00503d50 */
    GLI_g_pfn_SetCommonData("ConvertBufferMipMapping", GLI_gs_p_ConvertBufferMipMapping);
    /* 0x004a7208 */
    GLI_g_pfn_SetCommonData("RenderingCounterPointer", (void *)&GLD_PC_g_lRenderingCounter);

    GLI_g_pfn_SetCommonData("DrawSem",                 (void *)fn_hGetDrawSemaphore());

    GLI_g_pfn_SetCommonData("GliCaps",                 (void *)&GLI_PC_g_stGliCaps);
    /* 0x00501644 */
    GLI_g_pfn_SetCommonData("NumberOfTextureToCreate", (void *)&GLI_gs_lNumberOfTextureToCreate);

    pfn_SetCommonFct = (pfn_SetCommonFct_t)GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_lSetCommonFct");

    pfn_SetCommonFct("SetGlobalAlpha",                   (void *)&GLI_vSetGlobalAlpha);
    pfn_SetCommonFct("SerialProjection",                 (void *)&GLI_xSerialProjection);
    pfn_SetCommonFct("IsGliInit",                        (void *)&GLI_xIsGliInit);
    pfn_SetCommonFct("TmpMalloc",                        (void *)&GLI_PC_fn_p_vTmpMallocSlot);
    pfn_SetCommonFct("TmpFree",                          (void *)&GLI_fn_vTmpFree);
    pfn_SetCommonFct("ErmPrintMessage",                  (void *)&Erm_fn_v_PrintErrMsg);
    pfn_SetCommonFct("ComputeTextureSize",               (void *)&GLI_PC_fn_lSumSizeOfLoadedTextures);
    pfn_SetCommonFct("CompressTex565",                   (void *)&GLI_PC_fn_vCompressTex565);
    pfn_SetCommonFct("CompressTex4444",                  (void *)&GLI_PC_fn_vCompressTex4444);
    pfn_SetCommonFct("CompressTex1555",                  (void *)&GLI_PC_fn_vCompressTex1555);
    pfn_SetCommonFct("DivideBitmapSurfaceBy2",           (void *)&GLI_DivideBitmapSurfaceBy2);
    pfn_SetCommonFct("DivideBitmapSurfaceBy2NonZero",    (void *)&GLI_DivideBitmapSurfaceBy2NonZero);
    pfn_SetCommonFct("DivideBitmapSurfaceBy2Palette",    (void *)&GLI_vDivideBitmapSurfaceBy2NonZero);
    pfn_SetCommonFct("VerifyTextureIsReallyAlpha",       (void *)&GLI_PC_ulVerifyTextureIsReallyAlpha);
    pfn_SetCommonFct("LoadTextureInTexelField",          (void *)&GLI_xLoadTextureInTexelField);
    pfn_SetCommonFct("ReloadTextures",                   (void *)&GLI_vReloadTextures);
    pfn_SetCommonFct("AddDisplayMode",                   (void *)&GLI_PC_fn_vAddDisplayMode);
    pfn_SetCommonFct("BlitStretched16b",                 (void *)&GLD_fn_vBlitStretched16b);
    pfn_SetCommonFct("GetDefinedPixelFormat",            (void *)&GLD_fn_p_stGetDefinedPixelFormat);
    pfn_SetCommonFct("AddDefinedPixelFormat",            (void *)&GLD_fn_lAddDefinedPixelFormat);
    pfn_SetCommonFct("ComputeWaitFrameForSmoothSynchro", (void *)&GLD_PC_lComputeWaitFrameForSmoothSynchro);
    pfn_SetCommonFct("SimulateFlipSynchroWithoutVSync",  (void *)&GLD_vSimulateFlipSynchroWithoutVSync);
    pfn_SetCommonFct("ReadIniString",                    (void *)&GLI_PC_fn_vReadIniString);
    pfn_SetCommonFct("WriteIniString",                   (void *)&GLI_PC_fn_vWriteIniString);
    pfn_SetCommonFct("TimerGetCounter",                  (void *)&fn_vTimerGetCounter);
    pfn_SetCommonFct("TimerTickPerSecond",               (void *)&fn_ulTimerTickPerSecond);
    pfn_SetCommonFct("AddToProgressBar",                 (void *)&GLI_AddToProgressBar);

    *GLI_DRV_vDoOpaqueTextureSelection_PTR = (void (*)(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *))
                                             GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vDoOpaqueTextureSelection");
    *GLI_DRV_vWrite16bBitmapToBackBuffer = (void (*)(void *, long, long, long, long, long, long))
                                           GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vWrite16bBitmapToBackBuffer");
    *GLI_DRV_vAddBlackPolygon        = (void (*)(long, long, long, long)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vAddBlackPolygon");
    *GLI_DRV_vNoBlackPolygon         = (void (*)(void)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vNoBlackPolygon");
    *GLI_DRV_vComputeFogEffect_PTR   = (void (*)(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *))
                                       GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vComputeFogEffect");
    *GLI_DRV_bBeginScene             = (int  (*)(void)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_bBeginScene");
    *GLI_DRV_bEndScene_              = (int  (*)(void))                                            GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_bEndScene");
    *GLI_DRV_vSendSpriteToClip_      = (void (*)(struct GLI_tdstAligned2DVector_ *, MTH_tdxReal, struct GLI_tdstInternalGlobalValuesFor3dEngine_ *))
                                       GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vSendSpriteToClip");
    *GLI_DRV_vSendSpriteToClipWithUV_= (void (*)(struct GLI_tdstAligned2DVector_ *, MTH_tdxReal *, MTH_tdxReal, struct GLI_tdstInternalGlobalValuesFor3dEngine_ *))
                                       GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vSendSpriteToClipWithUV");
    *GLI_DRV_vSendSpriteToClipWithColors_ = (void (*)(struct GLI_tdstAligned2DVector_ *, unsigned long *, MTH_tdxReal, struct GLI_tdstInternalGlobalValuesFor3dEngine_ *))
                                            GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vSendSpriteToClipWithColors");
    *GLI_DRV_vSendSingleLineToClip_  = (void (*)(struct GLD_tdstViewportAttributes_ *, struct GLI_tdstAligned3DVector_ *, struct GLI_tdstAligned2DVector_ *, struct GLI_tdstAligned3DVector_ *, struct GLI_tdstAligned2DVector_ *, struct GLI_tdstInternalGlobalValuesFor3dEngine_ *, long, struct GEO_tdstColor *))
                                       GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vSendSingleLineToClip");
    *GLI_DRV_vDownLoadTextures       = (void (*)(long, long, int)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vDownLoadTextures");
    *GLI_DRV_vUnLoadTextures         = (void (*)(void)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vUnLoadTextures");
    *GLI_DRV_lGetSizeOfTexture       = (long (*)(struct GLI_tdstTexture_ *)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_lGetSizeOfTexture");
    *GLI_DRV_vFlipDevice             = (void (*)(void)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vFlipDevice");
    *GLI_DRV_vFlipDeviceWithSyncro_  = (void (*)(void)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vFlipDeviceWithSyncro");
    *GLI_DRV_vClearDevice            = (void (*)(int, int, unsigned long)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vClearDevice");
    GLI_DRV_g_xInitDriver            = (pfn_GLI_DRV_xInitDriver_t) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_xInitDriver");
    *GLI_DRV_vCloseDriver            = (void (*)(void)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vCloseDriver");
    *GLI_DRV_vClearZBufferRegion     = (void (*)(long, long, long, long)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vClearZBufferRegion");
    *GLI_DRV_fnl_EnumModes           = (long (*)(char *, char *)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_fnl_EnumModes");
    *GLI_DRV_hChangeMode             = (long (*)(int, long, long, long)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_hChangeMode");
    *GLI_DRV_bLockDevice             = (int  (*)(void **, long *)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_bLockDevice");
    *GLI_DRV_bUnlockDevice           = (int  (*)(void)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_bUnlockDevice");
    *GLI_DRV_bPrepareForGliWindowed  = (int  (*)(void *)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_bPrepareForGliWindowed");
    *GLI_DRV_vPrepareForGliFullScreen = (void (*)(void *)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vPrepareForGliFullScreen");
    *GLI_DRV_vActivateGli            = (void (*)(void *, int)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vActivateGli");
    *GLI_DRV_vReadaptDisplay_        = (void (*)(void)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vReadaptDisplay");
    *GLI_DRV_bWindowedModeIsOptimized = (int  (*)(void)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_bWindowedModeIsOptimized");
    *GLI_DRV_vOptimizedWindowedMode  = (void (*)(void)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vOptimizedWindowedMode");
    *GLI_DRV_vNonOptimizedWindowedMode = (void (*)(void)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vNonOptimizedWindowedMode");
    *GLI_DRV_xClearViewingList       = (void (*)(void)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_xClearViewingList");
    *GLI_DRV_xSendListToViewport_    = (void (*)(struct GLD_tdstViewportAttributes_ *)) GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_xSendListToViewport");
    *GLI_DRV_vSetZClip_PTR           = (void (*)(MTH_tdxReal, struct GLI_tdstInternalGlobalValuesFor3dEngine_ *))
                                       GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vSetZClip");
    *GLI_DRV_vSetClipWindow_PTR      = (void (*)(MTH_tdxReal, MTH_tdxReal, MTH_tdxReal, MTH_tdxReal, struct GLI_tdstInternalGlobalValuesFor3dEngine_ *))
                                       GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_vSetClipWindow");
    *GLI_DRV_xSendElementTIToClip_TRIANGLES = (void (*)(void *, struct GLI_tdstInternalGlobalValuesFor3dEngine_ *))
                                              GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_xSendElementTIToClip_TRIANGLES");

    *GLI_DRV_vSendSingleTrianglesToClip_ = (void (*)(struct GLI_tdstAligned2DVector_ *, struct GLI_tdst2DUVValues_ *, struct GLI_tdstInternalGlobalValuesFor3dEngine_ *))
                                           GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_xSendSingleTriangleToClip_TRIANGLES");

    *GLI_DRV_lRequest                = (void *)GLI_PC_M_pfnGetDriverProc(GLI_g_hDll,"GLI_DRV_lRequest");

    return 1;
}

void __cdecl GLI_fnv_SetDllFileName(const char *szBaseName)
{
    sprintf((char *)GLI_PC_g_szDllFileName,
            GLI_PC_C_szDllFmt,
            szBaseName,
            GLI_PC_C_szDllSuffix);
}

/* 0x00421e80 */
void __cdecl GLI_fnv_SetDllName(const char *name)
{
    strcpy((char *)GLI_PC_g_szConfiguredDllName, name);
}

/* 0x00421eb0 */
void GLI_fnv_SetDriverName(char *name)
{
    strcpy((char *)GLI_PC_g_szEnumModesDriver, name);
}

/* 0x00421ee0 */
void GLI_fnv_SetDeviceName(char *name)
{
    strcpy((char *)GLI_PC_g_szEnumModesDevice, name);
}

static unsigned long GLI_PC_g_ulModeRequestedFlag;   /* 0x00504804 */

void GLI_fnv_SetModeByString(char *szMode)
{
    char *p;

    *szMode = '1';
    GLI_PC_g_ulModeRequestedFlag = 1;
    p = strchr(szMode, '-');
    if (p != (char *)0)
    {
        GLI_PC_g_ulRequestedWidth = (unsigned long)atoi(p + 1);
        p = strchr(p + 1, 'x');
        if (p != (char *)0)
        {
            GLI_PC_g_ulRequestedHeight = (unsigned long)atoi(p + 1);
            p = strchr(p + 1, 'x');
            if (p != (char *)0)
                GLI_PC_g_ulRequestedBpp = (unsigned long)atoi(p + 1);
        }
    }
}

/* 0x00421f90 */
void __cdecl GLI_xClearViewingList(void)
{
    (*GLI_DRV_xClearViewingList)();
}

/* 0x00421fa0 */
void __cdecl GLI_xSendListToViewport(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    (*GLI_DRV_xSendListToViewport_)(p_stVpt);
}

/* 0x00421fb0 */
void __cdecl GLI_ClearZBufferRegion(long lXStart,long lXEnd,long lYStart,long lYEnd)
{
    (*GLI_DRV_vClearZBufferRegion)(lXStart, lXEnd, lYStart, lYEnd);
}

/* 0x00421fd0 */
void __cdecl GLI_PC_fn_vWrite16bBitmapToBackBuffer(void *p_vBuffer, long lPitch, long lHeight,
                                                   long lArg4, long lArg5, long lArg6, long lArg7)
{
    (*GLI_DRV_vWrite16bBitmapToBackBuffer)(p_vBuffer, lPitch, lHeight, lArg4, lArg5, lArg6, lArg7);
}

/* 0x00422000 */
void __cdecl GLI_PC_fn_vSetAMirrorIsDetected(int bDetected)
{
    GLI_BIG_GLOBALS->lAMirrorIsDetected = (bDetected != 0) ? 3 : 0;
}

/* 0x00422020 */
int __cdecl GLI_fn_cWindowedModeIsOptimized(void)
{

    return (*GLI_DRV_bWindowedModeIsOptimized)() != 0;
}

/* 0x00422030 */
void __cdecl GLI_fn_vOptimizedWindowedMode(void)
{
    (*GLI_DRV_vOptimizedWindowedMode)();
}

/* 0x00422040 */
void __cdecl GLI_fn_vNonOptimizedWindowedMode(void)
{
    (*GLI_DRV_vNonOptimizedWindowedMode)();
}

void * __cdecl GLI_PC_fn_p_vTmpMallocSlot(uint32_t ulSize)
{
    return TMP_fnp_vMalloc(ulSize);
}

/* 0x00422060 */
unsigned long __cdecl GLI_fn_lIsFullScreenMode(void)
{
    return GLI_PC_a_stDisplayMode[GLI_PC_g_lCurrentModeIndex].ulFullScreen;
}

unsigned long __cdecl GLI_fn_lDisplayModeWidth(void)
{
    return GLI_PC_a_stDisplayMode[GLI_PC_g_lCurrentModeIndex].ulWidth;
}

unsigned long __cdecl GLI_fn_lDisplayModeHeight(void)
{
    return GLI_PC_a_stDisplayMode[GLI_PC_g_lCurrentModeIndex].ulHeight;
}

unsigned long __cdecl GLI_PC_fn_ulDisplayModeBpp(void)
{
    return GLI_PC_a_stDisplayMode[GLI_PC_g_lCurrentModeIndex].ulBpp;
}

void __cdecl GLI_PC_fn_vAddDisplayMode(long lModeId, long lWidth, long lHeight, long lBpp)
{
    GLI_PC_tdstDisplayMode         *p_stTable = GLI_PC_a_stDisplayMode;
    GLI_PC_tdstStandardDisplayMode *p_stStd   = GLI_PC_a_stStandardDisplayMode;
    long           lIndex   = 0;
    int            bDid640or800 = 0;

    while (lIndex < (long)GLI_PC_g_ulNbDisplayModes
           && (lWidth > (long)p_stTable[lIndex].ulWidth
               || (lWidth == (long)p_stTable[lIndex].ulWidth && lHeight > (long)p_stTable[lIndex].ulHeight))) {
        lIndex++;
    }

    if (lIndex != (long)GLI_PC_g_ulNbDisplayModes) {
        memmove(&p_stTable[lIndex + 1], &p_stTable[lIndex],
                (size_t)((GLI_PC_g_ulNbDisplayModes - lIndex) * sizeof(GLI_PC_tdstDisplayMode)));
    }

    if (lWidth == 0x280 && lHeight == 0x1E0 && lBpp == 0x10) {
        int bFlag800 = (p_stStd[1].ucEnabled != 0);
        p_stStd[0].ucEnabled = 1;
        p_stStd[0].lModeIndex = lIndex;
        if (bFlag800 && p_stStd[1].lModeIndex >= lIndex) {
            p_stStd[1].lModeIndex += 1;
        }
        bDid640or800 = 1;
    } else if (lWidth == 0x320 && lHeight == 0x258 && lBpp == 0x10) {
        p_stStd[1].ucEnabled = 1;
        p_stStd[1].lModeIndex = lIndex;
        bDid640or800 = 1;
    }

    if (bDid640or800) {

        if (p_stStd[2].ucEnabled != 0 && p_stStd[2].lModeIndex >= lIndex) {
            p_stStd[2].lModeIndex += 1;
        }
    } else if (lWidth == 0x400 && lHeight == 0x300 && lBpp == 0x10) {
        p_stStd[2].ucEnabled = 1;
        p_stStd[2].lModeIndex = lIndex;
    }

    GLI_PC_a_stDisplayMode[lIndex].ulFullScreen = (unsigned long)lModeId;
    GLI_PC_a_stDisplayMode[lIndex].ulWidth      = (unsigned long)lWidth;
    GLI_PC_a_stDisplayMode[lIndex].ulHeight     = (unsigned long)lHeight;
    GLI_PC_a_stDisplayMode[lIndex].ulBpp        = (unsigned long)lBpp;
    GLI_PC_g_ulNbDisplayModes++;
}

/* 0x004221D0 */
long __cdecl pc_GLI_lIsResolutionAvailable(long lSlot)
{
    if (lSlot < 0 || lSlot > 2)
        return 0;
    return (char)GLI_PC_a_stStandardDisplayMode[lSlot].ucEnabled;
}

/* 0x004221F0 */
long __cdecl pc_GLI_lGetNbResolutions(void)
{
    return (long)GLI_PC_g_ulNbDisplayModes;
}

/* 0x00422200 */
long __cdecl pc_GLI_lGetCurrentResolution(void)
{
    long lSlot;

    for (lSlot = 0; lSlot < 3; lSlot++)
    {
        if (GLI_PC_a_stStandardDisplayMode[lSlot].ucEnabled != 0
            && GLI_PC_a_stStandardDisplayMode[lSlot].lModeIndex == GLI_PC_g_lCurrentModeIndex)
            return lSlot;
    }
    return 3;
}

/* 0x00422230 */
long __cdecl pc_GLI_bGetResolutionSize(long lMode, long *p_lWidth, long *p_lHeight)
{
    if (lMode < 0 || lMode >= (long)GLI_PC_g_ulNbDisplayModes)
        return 0;
    *p_lWidth  = GLI_PC_a_stDisplayMode[lMode].ulWidth;
    *p_lHeight = GLI_PC_a_stDisplayMode[lMode].ulHeight;
    return 1;
}

/* 0x00422270 */
long __cdecl GLI_fn_lGetDisplayModeDescription(long lMode, char *szName)
{
    long lWidth, lHeight;

    if (!pc_GLI_bGetResolutionSize(lMode, &lWidth, &lHeight))
        return 0;
    sprintf(szName, "%dx%d", (int)lWidth, (int)lHeight);
    return 1;
}

long __cdecl GLI_fn_lRequestNewDisplayMode(long lSlot)
{
    if (GLI_PC_gs_lDeferredModeSentinel != -1) {
        return 0;
    }
    if (GLI_PC_a_stStandardDisplayMode[lSlot].ucEnabled != 0 &&
        GLI_PC_a_stStandardDisplayMode[lSlot].lModeIndex == GLI_PC_g_lCurrentModeIndex) {
        return 1;
    }
    GLI_PC_gs_lDeferredModeSentinel = lSlot;

    GAM_PC_fn_vPostResumeAfterFocus();
}
long __cdecl GLI_PC_fn_bApplyDeferredMode(void)
{
    int idx = GLI_PC_gs_lDeferredModeSentinel;            /* 0x004a0484 */
    if (idx == -1 || idx > 2)
        return 0;
    if (GLI_PC_a_stStandardDisplayMode[idx].ucEnabled == 0)
        return 0;
    GLI_PC_g_lCurrentModeIndex = GLI_PC_a_stStandardDisplayMode[idx].lModeIndex;
    GLI_vCloseGli();
    GLI_xInitGli();
    GLI_vComputeTextures();
    GLD_fn_bChangeDeviceDisplayMode(0);
    GAM_fn_vActualizeAllGameViewportSize();
    GLI_PC_gs_lDeferredModeSentinel = -1;                 /* 0x004a0484 */
    return 1;
}

/* 0x00422360 */
long __cdecl GLI_fn_iSaveCurrentDisplayMode(void)
{
    char szMode[32];

    sprintf(szMode, "%d - %d x %d x %d", (int)GLI_fn_lIsFullScreenMode(), (int)GLI_fn_lDisplayModeWidth(), (int)GLI_fn_lDisplayModeHeight(), (int)GLI_PC_fn_ulDisplayModeBpp());
    GLI_PC_fn_vWriteIniString("Rayman2", "GLI_Mode", szMode);
    return 1;
}

long __cdecl GLI_PC_lFindDisplayMode(unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBpp)
{
    GLI_PC_tdstDisplayMode *p_stTable = GLI_PC_a_stDisplayMode;
    long           lCount   = (long)GLI_PC_g_ulNbDisplayModes;
    long           lIndex;

    for (lIndex = 0; lIndex < lCount; lIndex++) {
        if (ulWidth  == p_stTable[lIndex].ulWidth &&
            ulHeight == p_stTable[lIndex].ulHeight &&
            ulBpp    == p_stTable[lIndex].ulBpp) {
            GLI_PC_g_lCurrentModeIndex = lIndex;
            return lIndex;
        }
    }
    return -1;
}

long __cdecl GLI_fn_lChooseDisplayMode(void)
{
    long (__cdecl *pfnFindMode)(unsigned long, unsigned long, unsigned long) =
        GLI_PC_lFindDisplayMode;
    GLI_PC_g_lCurrentModeIndex = -1;
    GLI_PC_g_lCurrentModeIndex = pfnFindMode(GLI_PC_g_ulRequestedWidth,
                                       GLI_PC_g_ulRequestedHeight,
                                       GLI_PC_g_ulRequestedBpp);
    if (GLI_PC_g_lCurrentModeIndex == -1) {
        GLI_PC_g_lCurrentModeIndex = pfnFindMode(0x280, 0x1E0, 0x10);
        if (GLI_PC_g_lCurrentModeIndex == -1) {
            GLI_PC_g_lCurrentModeIndex = 0;
        }
    }
    return 1;
}
long __cdecl GLI_PC_bInitDisplayModes(void)
{
    char acTitle[256];
    char acBody[1024];

    GLI_PC_g_ulNbDisplayModes = 0;        /* 0x004A7238 */
    GLI_PC_a_stStandardDisplayMode[0].ucEnabled = 0;   /* 0x504300 */
    GLI_PC_a_stStandardDisplayMode[1].ucEnabled = 0;   /* 0x504308 */
    GLI_PC_a_stStandardDisplayMode[2].ucEnabled = 0;   /* 0x504310 */

    /* 0x00504850 */
    if (!(*GLI_DRV_fnl_EnumModes)(
            (char *)GLI_PC_g_szEnumModesDriver, (char *)GLI_PC_g_szEnumModesDevice)) {

        sprintf(acTitle, GLI_PC_C_szErrTitle,
                (const char *)GLI_PC_g_szConfiguredDllName);
        sprintf(acBody, GLI_PC_C_szErrBodyProblem,
                (const char *)GLI_PC_g_szEnumModesDriver, (const char *)GLI_PC_g_szEnumModesDevice);
        Erm_fn_iMessageBox(acBody, acTitle, 0x40010);
        return 0;
    }

    if (GLI_PC_g_ulNbDisplayModes == 0) {   /* 0x004A7238 */

        sprintf(acTitle, GLI_PC_C_szErrTitle,
                (const char *)GLI_PC_g_szConfiguredDllName);
        sprintf(acBody, GLI_PC_C_szErrBodyCould,
                (const char *)GLI_PC_g_szEnumModesDriver, (const char *)GLI_PC_g_szEnumModesDevice);
        Erm_fn_iMessageBox(acBody, acTitle, 0x40010);
        return 0;
    }

    return 1;
}

void __cdecl GLI_fn_vSetBrightness(long lValue)
{
    if (lValue < 0) {
        lValue = 0;
    } else if (lValue >= 100) {
        lValue = 100;
    }
    GLI_g_xBrightness = (float)lValue * GLI_K_xOneOver100;
}

long __cdecl GLI_fn_lGetBrightness(void)
{
    return (long)(GLI_g_xBrightness * GLI_K_x100);
}

/* 0x0042BC20 */
void __cdecl GLD_fn_vBlitStretched16b(long lWDst, long lHDst, unsigned short *pusBufferDst, long lPitch, long lWSrc, long lHSrc, unsigned short *pusBufferSrc)
{
    long            alYMap[0x800];
    long            alXMap[0x800];
    long            lSum;
    long            lCount;
    long            lQuot;
    long           *plMap;
    long           *plRow;
    long            lRow;
    long            lCol;
    long            lBase;

    if (0 < lWDst) {
        lSum = 0;
        plMap = alXMap;
        lCount = lWDst;
        do {
            lQuot = lSum / lWDst;
            lSum += lWSrc;
            *plMap = lQuot;
            lCount--;
            plMap++;
        } while (lCount != 0);
    }
    if (0 < lHDst) {
        lSum = 0;
        plMap = alYMap;
        lCount = lHDst;
        do {
            lQuot = lSum / lHDst;
            lSum += lHSrc;
            *plMap = lQuot * lWSrc;
            lCount--;
            plMap++;
        } while (lCount != 0);

        plRow = alYMap;
        lRow = lHDst;
        do {
            if (0 < lWDst) {
                lBase = *plRow;
                plMap = alXMap;
                lCol = lWDst;
                do {
                    *pusBufferDst = pusBufferSrc[lBase + *plMap];
                    pusBufferDst++;
                    plMap++;
                    lCol--;
                } while (lCol != 0);
            }
            pusBufferDst += lPitch - lWDst;
            plRow++;
            lRow--;
        } while (lRow != 0);
    }
}

#define GLI_PC_M_ulPack4444Texel(x) \
    ((((x) & 0xf000ul) + ((x) & 0xf0ul) * 0x1000ul) * 0x100ul + ((x) & 0xf0000000ul) + (((x) >> 4) & 0xf0000ul))

#define GLI_PC_M_ulPack1555Texel(x) \
    ((((x) & 0xf800ul) + ((x) & 0xf8ul) * 0x2000ul) * 0x400ul + ((x) & 0x80000000ul) + (((x) >> 3) & 0x1f0000ul))
