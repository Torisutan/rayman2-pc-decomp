#include "GLI/watrplan.h"
#include "GLI/GLI_globals.h"
#include "GLI/GLI_BigGlobals.h"

#include <math.h>

static float               GLI_PC_s_xCosPhaseCoef;
static const unsigned long GLI_PC_ulCosPhaseTimeScaleBits = 0x3C51B717u;
#define GLI_M_xCosPhaseTimeScale  (*(const float *)&GLI_PC_ulCosPhaseTimeScaleBits)

float                GLI_PC_g_xFloatToIntMagic;          /* 0x004A7244 */
static unsigned char GLI_PC_s_bCosTableNotInit = 1;      /* 0x004A06FC */
static long          GLI_PC_s_lWaterUnusedCoef1;         /* 0x004A06EC */
static long          GLI_PC_s_lWaterUnusedCoef2;         /* 0x004A06F0 */
static long          GLI_PC_s_lWaterUnusedCoef3;         /* 0x004A06F4 */
MTH_tdxReal          GLI_PC_g_xWaterDepthColorRange;     /* 0x004A06F8 */
extern long xSinusEffectDepthStart;     /* 0x0050401C */
static long GLI_PC_s_lWaterUnused1;     /* 0x0050405C */
static long GLI_PC_s_lWaterUnused2;     /* 0x00504084 */
#include "GLI/misc_trivial.h"

/* 0x00423990 */
void __cdecl GLI_vSetWaterplane(struct GLD_tdstViewportAttributes_ *p_stVpt, MTH3D_tdstVector *p_stNormale,
                                MTH_tdxReal xDistance)
{
    (void)p_stVpt;
    GLI_PC_g_a3_xMirrorPlaneNormal[0] = p_stNormale->xX;
    GLI_PC_g_a3_xMirrorPlaneNormal[1] = p_stNormale->xY;
    GLI_PC_g_a3_xMirrorPlaneNormal[2] = p_stNormale->xZ;
    GLI_PC_g_xMirrorPlaneDistance     = xDistance;
}

void __cdecl GLI_vSetWaterplaneOn(void)
{
    GLI_M_WaterDepthColorFlags |= GLI_C_l2DPlaneIsEnable;
}

void __cdecl GLI_vSetWaterplaneOff(void)
{
    GLI_M_WaterDepthColorFlags &= ~GLI_C_l2DPlaneIsEnable;
}

void __cdecl GLI_vWaterplaneDisable2DSinus(void)
{
    GLI_M_WaterDepthColorFlags |= GLI_C_lWaterPlaneNoSinusMoves;
}

static const float GLI_PC_xNegOneConst = -1.0f;

void __cdecl GLI_vFogWaterPlaneEffect(GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals,
                                                    long   lFirstVertex,
                                                    long   lNbVertices)
{
    float          fVar1;
    float          fVar2;
    GEO_tdstColor *p_stColor;
    MTH_tdxReal   *p_xDepth;
    GEO_tdstColor *p_stLastColor;

    if (((GLI_M_WaterDepthColorFlags & 1UL) != 0) && ((GLI_M_WaterDepthColorFlags & GLI_C_lWaterPlaneNoFog) == 0)) {
        fVar1 = GLI_PC_xNegOneConst / GLI_PC_g_xWaterDepthColorRange;
        p_stColor = p_stGlobals->GLI_aDEF_stColorsRLID + lFirstVertex;
        p_stLastColor = p_stColor + lNbVertices;
        p_xDepth = p_stGlobals->GLI_aDEF_xWaterPlaneDepth + lFirstVertex;
        for (; p_stColor < p_stLastColor; p_stColor++) {

            if (*(long *)p_xDepth < 0) {
                /* 0x504070 */
                if (*p_xDepth <= -GLI_PC_g_xWaterDepthColorRange) {
                    p_stColor->xR = p_stColor->xR + GLI_M_pWaterDepthColorCoef[0];
                    p_stColor->xG = GLI_M_pWaterDepthColorCoef[1] + p_stColor->xG;
                    fVar2 = GLI_M_pWaterDepthColorCoef[2];
                } else {
                    fVar2 = *p_xDepth * fVar1;
                    p_stColor->xR = fVar2 * GLI_M_pWaterDepthColorCoef[0] + p_stColor->xR;
                    p_stColor->xG = fVar2 * GLI_M_pWaterDepthColorCoef[1] + p_stColor->xG;
                    fVar2 = fVar2 * GLI_M_pWaterDepthColorCoef[2];
                }
                p_stColor->xB = fVar2 + p_stColor->xB;
            }
            p_xDepth++;
        }
    }
}

void __cdecl GLI_vInitWaterplaneModule(void)
{

    GLI_PC_g_xFloatToIntMagic = (float)(pow(2.0, 23.0) * 3.0);

    if (GLI_PC_s_bCosTableNotInit != 0) {
        static const unsigned __int64 kStepBits = ((unsigned __int64)0x3FB921FBUL << 32) | 0x60000000UL;
        const double kStep = *(const double *)&kStepBits;
        float *p_aTable = GLI_M_p2CosTable;
        int i;
        for (i = 0; i < 64; i++) {
            p_aTable[i] = (float)(2.0 * cos((double)i * kStep));
        }
    }
    GLI_PC_s_bCosTableNotInit = 0;

    GLI_M_WaterDepthColorFlags = 0;     /* 0x504080 */
    GLI_PC_s_lWaterUnused1 = 0;
    GLI_PC_s_lWaterUnused2 = 0x20;
    GLI_M_pWaterDepthColorCoef[0] = -0.6f;   /* 0x504070 */
    GLI_M_pWaterDepthColorCoef[1] = -0.3f;   /* 0x504074 */
    GLI_M_pWaterDepthColorCoef[2] = -0.4f;   /* 0x504078 */
    GLI_PC_s_lWaterUnusedCoef1 = 0x3f333333;
    GLI_PC_s_lWaterUnusedCoef2 = 0x3fb33333;
    GLI_PC_s_lWaterUnusedCoef3 = 0xc0a00000;
    GLI_PC_g_xWaterDepthColorRange = 7.0f;
    GLI_PC_g_a3_xMirrorPlaneNormal[0] = 0;
    GLI_PC_g_a3_xMirrorPlaneNormal[2] = 0;
    GLI_PC_g_a3_xMirrorPlaneNormal[1] = 1.0f;
    GLI_PC_g_xMirrorPlaneDistance     = 0;
    GLI_M_stSinEffectAmp.xX = 1.0f;                   /* 0x5040D0 */
    *(long *)&GLI_M_stSinEffectAmp.xY = 0;            /* 0x5040D4 */
    *(long *)&GLI_M_stSinEffectAmp.xZ = 0;            /* 0x5040D8 */
    GLI_M_a3_lSinEffectFreq[0]  = 1;   /* 0x5042E0 */
    GLI_M_a3_lSinEffectFreq[1]  = 0;   /* 0x5042E4 */
    GLI_M_a3_lSinEffectFreq[2]  = 0;   /* 0x5042E8 */
    GLI_M_a3_lSinEffectBase[0] = 0;    /* 0x5042F0 */
    GLI_M_a3_lSinEffectBase[1] = 0;    /* 0x5042F4 */
    GLI_M_a3_lSinEffectBase[2] = 0;    /* 0x5042F8 */
    xSinusEffectDepthStart = 0x41200000;
    g_cSinusEffectState = 0;
    g_cSinusEffectFlag = 0;   /* 0x00504088 */
}

/* 0x00423c00 */
void GLI_fn_SinusEffect_vSetState( char _cState )
{
    g_cSinusEffectState = _cState;
}

/* 0x00423c10 */
char GLI_fn_SinusEffect_vGetState( void )
{
    return g_cSinusEffectState;
}

/* 0x00423C20 */
void __cdecl GLI_fn_SinusEffect_vSetFlag(char _cFlag)
{
    g_cSinusEffectFlag = _cFlag;
}

/* 0x00423C30 */
char __cdecl GLI_fn_SinusEffect_vGetFlag(void)
{
    return g_cSinusEffectFlag;
}

/* 0x00423c40 */
char __cdecl GLI_fn_SinusEffect_cIsSecondViewportAffected(void)
{
    return (char)(g_cSinusEffectFlag & C_SinusEffect_cAffectSecondViewPort);
}

/* 0x00423C50 */
void __cdecl GLI_fn_SinusEffect_vSetFreq(long _lXFreq, long _lYFreq, long _lZFreq)
{
    GLI_M_a3_lSinEffectFreq[0] = _lXFreq;
    GLI_M_a3_lSinEffectFreq[1] = _lYFreq;
    GLI_M_a3_lSinEffectFreq[2] = _lZFreq;
}
#include "MTH/MTH3D.h"

/* 0x00423C70 */
void __cdecl GLI_fn_SinusEffect_vSetAmplitude(MTH3D_tdstVector *_p_stAmpVector)
{
    MTH3D_M_vCopyVector(&GLI_M_stSinEffectAmp, _p_stAmpVector);
}

void __cdecl GLI_vUpdateEffectData(unsigned long ulDeltaTime)
{

    MTH_tdxReal xFactor;
    float      *a3_xSinEffectBase = (float *)GLI_M_a3_lSinEffectBase;

    GLI_PC_s_xCosPhaseCoef = xFactor = (float)ulDeltaTime * GLI_M_xCosPhaseTimeScale;
    a3_xSinEffectBase[0] += GLI_M_a3_lSinEffectFreq[0] * xFactor;
    a3_xSinEffectBase[1] += GLI_M_a3_lSinEffectFreq[1] * xFactor;
    a3_xSinEffectBase[2] += GLI_M_a3_lSinEffectFreq[2] * xFactor;
}
#include "GLI/Object.h"
#include "GEO/GeoObj.h"

static float GLI_PC_xSinusPhaseScale = 1.0f; /* 0x004A0700 */

void __cdecl GLI_PC_fn_vSetSinusEffectVertexColors(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals,
                                                  long   lFirstVertex,
                                                  long   lNbVertices)
{
    MTH_tdxReal *pfRLIAmp  = a3_lSinRLIAmp;
    MTH_tdxReal *pfRLIBase = a3_lSinRLIBase;
    float *pfBase    = (float *)GLI_M_a3_lSinEffectBase;
    MTH_tdxReal      *p_xColor;
    MTH_tdxReal      *p_xLastColor;
    MTH3D_tdstVector *p_stPoint;
    float  fIdx;
    unsigned long uIdx;
    float *pfCos;

    p_xColor = &p_stGlobals->GLI_aDEF_stColorsRLID[lFirstVertex].xR;
    p_xLastColor = p_xColor + lNbVertices * 4;
    p_stPoint = p_stGlobals->p_stObj->d_stListOfPoints;
    for (; p_xColor < p_xLastColor;) {

        fIdx = (pfBase[0] + (p_stPoint->xY + p_stPoint->xZ + p_stPoint->xX)
                + GLI_PC_g_xFloatToIntMagic) * GLI_PC_xSinusPhaseScale;
        uIdx = (*(unsigned long *)&fIdx) & 0x3f;

        pfCos = &GLI_M_p2CosTable[uIdx];
        *p_xColor++ = pfRLIAmp[0] * *pfCos + pfRLIBase[0];
        *p_xColor++ = pfRLIAmp[1] * *pfCos + pfRLIBase[1];
        *p_xColor++ = pfRLIAmp[2] * *pfCos + pfRLIBase[2];
        p_xColor++;
        p_stPoint++;
    }
}

void __cdecl GLI_PC_fn_vOffsetPointBySinusEffect(float *p_xPoint)
{
    float  fVar1;
    float  fNewX;
    float  fNewY;
    float  fIdx;
    float *pfBase = (float *)GLI_M_a3_lSinEffectBase;

    if (GLI_BIG_GLOBALS->lDisplayMenuIsDetected != 0) {
        fVar1 = GLI_fSinEffectBase;
    } else {
        fVar1 = GLI_PC_g_xFloatToIntMagic;
    }

    fIdx = p_xPoint[2] + (p_xPoint[1] + (fVar1 + pfBase[0]));
    fNewX = GLI_M_p2CosTable[(*(unsigned long *)&fIdx) & 0x3f] * GLI_M_stSinEffectAmp.xX
            + p_xPoint[0];
    fIdx = p_xPoint[2] + (p_xPoint[0] + fVar1 + pfBase[1]);
    fNewY = GLI_M_p2CosTable[(*(unsigned long *)&fIdx) & 0x3f] * GLI_M_stSinEffectAmp.xY
            + p_xPoint[1];
    fIdx = p_xPoint[1] + (p_xPoint[0] + fVar1 + pfBase[2]);
    p_xPoint[2] = GLI_M_p2CosTable[(*(unsigned long *)&fIdx) & 0x3f] * GLI_M_stSinEffectAmp.xZ
                + p_xPoint[2];
    p_xPoint[0] = fNewX;
    p_xPoint[1] = fNewY;
}

/* 0x00423E60 */
void __cdecl GLI_vSetSinusEffectOnRLIAmp(MTH_tdxReal xRed, MTH_tdxReal xGreen, MTH_tdxReal xBlue)
{
    a3_lSinRLIAmp[0] = xRed;
    a3_lSinRLIAmp[1] = xGreen;
    a3_lSinRLIAmp[2] = xBlue;
}

/* 0x00423E80 */
void __cdecl GLI_vSetSinusEffectOnRLIBase(MTH_tdxReal xRed, MTH_tdxReal xGreen, MTH_tdxReal xBlue)
{
    a3_lSinRLIBase[0] = xRed;
    a3_lSinRLIBase[1] = xGreen;
    a3_lSinRLIBase[2] = xBlue;
}

/* 0x00423EA0 */
void __cdecl GLI_vSetSinEffetBase(MTH_tdxReal xBase)
{
    GLI_fSinEffectBase = xBase;
}
extern long                a3_lSinEffectFreqSaved[3];
extern long                a3_xSinEffectBaseSaved[3];
extern MTH3D_tdstVector    stSinEffectAmpSaved;
extern MTH3D_tdstVector    stSinEffectVectorSaved;
extern MTH3D_tdstVector    stSinEffectVector;
extern long                xSinusEffectDepthStartSaved;
extern char                g_cSinusEffectStateSaved;
extern char                g_cSinusEffectFlagSaved;

/* 0x00423EB0 */
void __cdecl GLI_vSaveSinusContext(void)
{
    a3_lSinEffectFreqSaved[0] = GLI_M_a3_lSinEffectFreq[0];
    a3_lSinEffectFreqSaved[1] = GLI_M_a3_lSinEffectFreq[1];
    a3_lSinEffectFreqSaved[2] = GLI_M_a3_lSinEffectFreq[2];
    a3_xSinEffectBaseSaved[0] = GLI_M_a3_lSinEffectBase[0];
    a3_xSinEffectBaseSaved[1] = GLI_M_a3_lSinEffectBase[1];
    a3_xSinEffectBaseSaved[2] = GLI_M_a3_lSinEffectBase[2];
    stSinEffectAmpSaved = GLI_M_stSinEffectAmp;
    stSinEffectVectorSaved = stSinEffectVector;
    xSinusEffectDepthStartSaved = xSinusEffectDepthStart;
    g_cSinusEffectStateSaved = g_cSinusEffectState;
    g_cSinusEffectFlagSaved = g_cSinusEffectFlag;
}

/* 0x00423F60 */
void __cdecl GLI_vRestoreSinusContext(void)
{
    GLI_M_a3_lSinEffectFreq[0] = a3_lSinEffectFreqSaved[0];
    GLI_M_a3_lSinEffectFreq[1] = a3_lSinEffectFreqSaved[1];
    GLI_M_a3_lSinEffectFreq[2] = a3_lSinEffectFreqSaved[2];
    GLI_M_a3_lSinEffectBase[0] = a3_xSinEffectBaseSaved[0];
    GLI_M_a3_lSinEffectBase[1] = a3_xSinEffectBaseSaved[1];
    GLI_M_a3_lSinEffectBase[2] = a3_xSinEffectBaseSaved[2];
    GLI_M_stSinEffectAmp = stSinEffectAmpSaved;
    stSinEffectVector = stSinEffectVectorSaved;
    xSinusEffectDepthStart = xSinusEffectDepthStartSaved;
    g_cSinusEffectState = g_cSinusEffectStateSaved;
    g_cSinusEffectFlag = g_cSinusEffectFlagSaved;
}
