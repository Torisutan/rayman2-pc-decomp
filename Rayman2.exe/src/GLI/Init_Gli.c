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

#include "GLI/Specif/PC_DllInterface.h"
/* 0x00504840 */
void (*GLI_DRV_g_xInitDriver)(void *hWnd, unsigned long ulFullScreen, unsigned long ulWidth,
    unsigned long ulHeight, unsigned long ulBpp);   /* 0x00504840 */

typedef long (__cdecl *pfn_SetCommonData_t)(char const *, void *);

pfn_SetCommonData_t GLI_g_pfn_SetCommonData;

typedef long (__cdecl *pfn_GetDllInfo_t)(char const *, void *);
typedef long (__cdecl *pfn_SetCommonFct_t)(char const *, void *);

long g_lGliInit = 0;

static long GLI_PC_s_bFirstInitPending = 1;   /* 0x0049FD0C */

#define GLI_K_xRefreshRateMin  (40.0f)
#define GLI_K_xRefreshRateMax  (210.0f)

#include "GLI/GLI_BigGlobals.h"

#include "GLI/Brightness.h"
#define GLI_K_xOneOver100  (*(const float *)&GLI_K_xOneOver100_bits)
#define GLI_K_x100         (100.0f)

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

#include "ACP/ACP_types.h"
#include "GLI/VisuS_st.h"

#  define GLI_PC_UBIINI_NAME  "\\Ubi.ini"

#include "ERM/CpaError.h"

#include "GLI/Init_Gli.h"
#include "GLI/texture_lifecycle.h"
#include "GLD/GLD_Pub.h"
#include "MMG/SNA_reloc.h"
void          __cdecl GLI_PC_fn_vLoadTexGlobalsTail(void);     /* 0x00423640 */
void          __cdecl GLI_PC_fn_vLoadTexGlobalsFull(void);     /* 0x004237f0 */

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

#define GLI_PC_M_ulPack4444Texel(x) \
    ((((x) & 0xf000ul) + ((x) & 0xf0ul) * 0x1000ul) * 0x100ul + ((x) & 0xf0000000ul) + (((x) >> 4) & 0xf0000ul))

#define GLI_PC_M_ulPack1555Texel(x) \
    ((((x) & 0xf800ul) + ((x) & 0xf8ul) * 0x2000ul) * 0x400ul + ((x) & 0x80000000ul) + (((x) >> 3) & 0x1f0000ul))
