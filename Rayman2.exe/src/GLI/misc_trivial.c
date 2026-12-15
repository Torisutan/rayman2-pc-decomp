#include "GLI/misc_trivial.h"
#include "GLI/VisuSet.h"
#include "GLI/watrplan.h"
#include "GLI/Camera.h"
#include "GLI/Texture.h"
#include "GLI/GLI_globals.h"
#include "FIL/File.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "HIE/HIE_globals.h"
#include "MMG/SNA_reloc.h"
#include "GLI/texture_lifecycle.h"
#include "GLI/Init_Gli.h"
#include "MTH/MTH3D.h"
#include "GAM/GAM_types.h"
#include "GAM/GAM_globals.h"
#include "POS/POS_types.h"
#include "GLI/Object.h"
#include "GLI/Proj.h"
#include "GLI/sprite.h"
ISI_tdstColor *GLI_PC_g_p_stListOfRLI;   /* 0x004A72B0 */

#include "ISI/ISI_Ext.h"
#include "GLI/Cache.h"
#include "ERM/CpaError.h"

/* 0x005040B0 */
MTH_tdxReal GLI_PC_g_a3_xMirrorPlaneNormal[3];
MTH_tdxReal GLI_PC_g_xMirrorPlaneDistance;

long                a3_lSinEffectFreqSaved[3];      /* 0x00504090 */
MTH3D_tdstVector    stSinEffectAmpSaved;            /* 0x00504030 */
char                g_cSinusEffectStateSaved;       /* 0x00504020 */
char                g_cSinusEffectFlagSaved;        /* 0x00504060 */

MTH_tdxReal         a3_xSinEffectBaseSaved[3];      /* 0x00504050 */
MTH3D_tdstVector    stSinEffectVector;              /* 0x00504010 */
MTH3D_tdstVector    stSinEffectVectorSaved;         /* 0x005040C0 */
long                xSinusEffectDepthStart;         /* 0x0050401C */
long                xSinusEffectDepthStartSaved;    /* 0x0050404C */

#include "GLI/GLI_BigGlobals.h"

#pragma intrinsic(memcpy)

#include "GLI/VisuS_st.h"

#include "GEO/GeoSprit.h"
#include "GMT/GmtFunct.h"

#include "GLD/GLD_Pub.h"

#include "GLI/Vpt3D.h"
