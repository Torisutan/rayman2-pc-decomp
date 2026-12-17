#include "GLI/Cache.h"
#include "GLI/GLI_globals.h"
#include "GLI/Init_Gli.h"
#include "GLI/Init_Gli_helpers.h"
#include "GLI/sprite.h"
#include "GLI/Material.h"
#include "GLI/matstack.h"
#include "GLI/watrplan.h"
#include "GAM/GAM_types.h"
#include "GAM/Specif/PC_WinMain.h"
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

#include "SND/SND.h"

/* 0x504840 */
typedef void (__cdecl *pfn_GLI_DRV_xInitDriver_t)(HWND, DWORD, DWORD, DWORD, DWORD);

typedef long (__cdecl *pfn_SetCommonData_t)(char const *, void *);

typedef long (__cdecl *pfn_GetDllInfo_t)(char const *, void *);
typedef long (__cdecl *pfn_SetCommonFct_t)(char const *, void *);

#define GLI_K_xRefreshRateMin  (40.0f)
#define GLI_K_xRefreshRateMax  (210.0f)

#include "GLI/GLI_BigGlobals.h"

#include "GLI/Brightness.h"

/* 0x004A0484 */
static long GLI_PC_gs_lDeferredModeSentinel = -1;

MTH_tdxReal GLI_g_xBrightness = 0.5f;            /* 0x4A0488 */
static const unsigned long GLI_K_xOneOver100_bits = 0x3C23D70Au;
#define GLI_K_xOneOver100  (*(const float *)&GLI_K_xOneOver100_bits)
#define GLI_K_x100         (100.0f)

#include "GLI/Init_Gli_helpers.h"
#include "GLI/GLI_globals.h"
#include "GAM/GAM_types.h"
#include "GAM/Specif/PC_WinMain.h"
#include "GLI/cpu_timer.h"
#include "GLI/GLD.h"
#include "GLD/GLD_Pub.h"
#include "GLI/Camera.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "FIL/Specif/PC_Ini.h"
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

#include "ACP/ACP_types.h"
#include "GLI/VisuS_st.h"

#  define GLI_PC_UBIINI_NAME  "\\Ubi.ini"

#include "ERM/CpaError.h"

#include "GLI/Init_Gli.h"
#include "GLI/texture_lifecycle.h"
#include "GLD/GLD_Pub.h"
#include "MMG/SNA_reloc.h"
#include "GLI/misc_trivial.h"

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

unsigned long __cdecl GLI_fn_lDisplayModeBPP(void)
{
    return GLI_PC_a_stDisplayMode[GLI_PC_g_lCurrentModeIndex].ulBpp;
}

void __cdecl GLI_fn_lAddDisplayMode(long lModeId, long lWidth, long lHeight, long lBpp)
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
long __cdecl GLI_fn_lGetNumberOfDisplayModes(void)
{
    return (long)GLI_PC_g_ulNbDisplayModes;
}

/* 0x00422200 */
long __cdecl GLI_fn_lGetCurrentDisplayMode(void)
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
long __cdecl GLI_fn_lGetDisplayModeParameters(long lMode, long *p_lWidth, long *p_lHeight)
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

    if (!GLI_fn_lGetDisplayModeParameters(lMode, &lWidth, &lHeight))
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

    sprintf(szMode, "%d - %d x %d x %d", (int)GLI_fn_lIsFullScreenMode(), (int)GLI_fn_lDisplayModeWidth(), (int)GLI_fn_lDisplayModeHeight(), (int)GLI_fn_lDisplayModeBPP());
    GAM_fn_vWriteStringInUbiIniFile("Rayman2", "GLI_Mode", szMode);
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

        sprintf(acTitle, "%s setup error",
                (const char *)GLI_PC_g_szConfiguredDllName);
        sprintf(acBody, "Display initialisation error : problem during resolutions enumeration."
                        "\n\nDriver : %s\nDevice : %s\n\nPlease run install.",
                (const char *)GLI_PC_g_szEnumModesDriver, (const char *)GLI_PC_g_szEnumModesDevice);
        Erm_fn_iMessageBox(acBody, acTitle, MB_TOPMOST | MB_ICONSTOP | MB_OK);
        return 0;
    }

    if (GLI_PC_g_ulNbDisplayModes == 0) {   /* 0x004A7238 */

        sprintf(acTitle, "%s setup error",
                (const char *)GLI_PC_g_szConfiguredDllName);
        sprintf(acBody, "Display initialisation error : could not find any resolution."
                        "\n\nDriver : %s\nDevice : %s\n\nPlease run install.",
                (const char *)GLI_PC_g_szEnumModesDriver, (const char *)GLI_PC_g_szEnumModesDevice);
        Erm_fn_iMessageBox(acBody, acTitle, MB_TOPMOST | MB_ICONSTOP | MB_OK);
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

#define GLI_PC_M_ulPack4444Texel(x) \
    ((((x) & 0xf000ul) + ((x) & 0xf0ul) * 0x1000ul) * 0x100ul + ((x) & 0xf0000000ul) + (((x) >> 4) & 0xf0000ul))

#define GLI_PC_M_ulPack1555Texel(x) \
    ((((x) & 0xf800ul) + ((x) & 0xf8ul) * 0x2000ul) * 0x400ul + ((x) & 0x80000000ul) + (((x) >> 3) & 0x1f0000ul))
