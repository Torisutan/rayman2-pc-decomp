#include "GAM/GAM_globals.h"
#include "GLI/ui_reset_redraw.h"
#include "GLI/GLI_globals.h"

/* 0x005010E8 */
GLI_PC_tdstProgressUi GAM_PC_g_stUiSurface;
#include "GLI/Texture.h"
#include "GLI/misc_trivial.h"
#include "GAM/GAM_types.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/PlayAnim.h"
#include "GAM/ErrGame.h"
#include "GEO/Culling.h"
#include "HIE/HIE_types.h"
#include "AGO/AGO.h"
#include "GLI/GLD.h"
#include "ERM/CpaError.h"
#include "MOR/MOR.h"
#include "GAM/AlwAct.h"
#define GAM_g_hDevice3D             (g_stEngineStructure.hGLDDevice)             /* 0x500454 */
#define GAM_g_hGLDFixViewport       (g_stEngineStructure.hGLDFixViewport)        /* 0x5004D0 */
#define GAM_g_ulDisplayMode      (g_stEngineStructure.ulDisplayMode)           /* 0x5003E0 */

void fn_vDisplayFix(void)
{

    /* 0x00460670 */
    int bEnabledWrite;

    if (GAM_g_ucRefreshUi)
        GLI_RefreshUiSurfaceUnsynchronized(&GAM_PC_g_stUiSurface);

    GLI_ClearZBufferRegion(g_stEngineStructure.stFixViewportAttr.dwLeftInPixForClip, g_stEngineStructure.stFixViewportAttr.dwRightInPixForClip,
                           g_stEngineStructure.stFixViewportAttr.dwTopInPixForClip, g_stEngineStructure.stFixViewportAttr.dwBottomInPixForClip);

    GLI_xClearViewingList();

    if (GLD_bRequestWriteToViewport(GAM_g_hDevice3D, GAM_g_hGLDFixViewport,
                                    &g_stEngineStructure.stFixViewportAttr, (unsigned long *)&bEnabledWrite) == 0)
    {
        M_GameFatalError(E_uwGameCantWriteToViewPort);
    }

    GEO_fn_vComputeCameraParametersForCulling(&g_stEngineStructure.stFixViewportAttr, 0.0f);

    HIE_fn_bSendSPOToFixViewport(&g_stEngineStructure.stFixViewportAttr, GAM_g_ulDisplayMode);
    AGO_vDisplayGAUGES(&g_stEngineStructure.stFixViewportAttr);
    GLI_xSendListToViewport(&g_stEngineStructure.stFixViewportAttr);

    if (GLD_bWriteToViewportFinished(GAM_g_hDevice3D, GAM_g_hGLDFixViewport) == 0)
    {
        M_GameFatalError(E_uwGameCantWriteToViewPortFinished);
    }
}

/* 0x00419B50 */
void fn_vAskToDisplayVignette(char *szName)
{
    if (szName)
    {
        GAM_g_ucRefreshUi = 1;
        GLI_PC_fn_vSetProgressUiNameAndFormat(&GAM_PC_g_stUiSurface, szName, 2);
    }
    else
    {
        GAM_g_ucRefreshUi = 0;
        GLI_PC_fn_vDisableProgressUiAndClearName(&GAM_PC_g_stUiSurface);
    }
}
