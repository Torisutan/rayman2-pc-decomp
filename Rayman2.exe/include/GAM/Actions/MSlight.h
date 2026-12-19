#ifndef RAYMAN2_GAM_MSLIGHT_H
#define RAYMAN2_GAM_MSLIGHT_H

#if defined(D_MSLight_StructureDefine)
struct tdstMSLight_
{
    unsigned char    bLocalLight;
    unsigned char    bOnlyLocalLight;
    unsigned char    bGiroPhare;
    unsigned char    bPulsing;
    MTH3D_tdstVector stOffsetVect;
    MTH3D_tdstVector stAngle;
    MTH_tdxReal      xStepGiro;
    MTH_tdxReal      xStepPulse;
    MTH_tdxReal      xMaxRangePulse;
    MTH_tdxReal      xGiroAngle;
    struct GLI_tdstLight_ *p_stLight;
    void            *p_stVisuLight;
    void            *hLightInSector;

    unsigned char    ucNbRLIUse;
    unsigned char    ucFirstRLI;
    unsigned char    ucSecondRLI;
    MTH_tdxReal      ucBlendPercent;

};
#endif

typedef struct tdstMSLight_ * MS_tdxHandleToMSLight;

void __cdecl fn_vMSLightSetRLIParameter(void *hMSLight, long lNbRLI, long lIndex1, long lIndex2, long lPercent);   /* 0x00416D70 */

#include "cpa_expt.h"
#include "SCT/Sector.h"
#include "GAM/InitEnum.h"
struct tdstEngineObject_;

extern CPA_EXPORT unsigned long fn_ulLightSizeOf();
extern CPA_EXPORT void fn_vLightAlloc(struct tdstEngineObject_ *p_stObject);
extern CPA_EXPORT MS_tdxHandleToMSLight fn_h_LightRealAlloc();
extern CPA_EXPORT void fn_vLightFree(struct tdstEngineObject_ *p_stObject);
extern CPA_EXPORT void fn_vLightInit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern CPA_EXPORT void fn_vLightDesinit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern CPA_EXPORT void fn_vLightCopyClone(struct tdstEngineObject_ * _p_stObjectDest,struct tdstEngineObject_ * _p_stObjectSrc);
/* 0x00416020 */
extern CPA_EXPORT unsigned char fn_ucMSLightGetOnOff(MS_tdxHandleToMSLight h_MSLight);
/* 0x00407AA0 */
struct GLI_tdstLight_;
extern CPA_EXPORT struct GLI_tdstLight_ *fn_p_stMSLightGetLight(MS_tdxHandleToMSLight h_MSLight);
/* 0x00416270 */
extern CPA_EXPORT unsigned char fn_bMSLightGetGiroPhare(MS_tdxHandleToMSLight h_MSLight);
extern CPA_EXPORT unsigned char fn_bMSLightGetPulse(MS_tdxHandleToMSLight h_MSLight);
/* 0x00415FE0 */
extern CPA_EXPORT SECT_tdxHandleOfElementLstDNMLights fn_hMSLightGetLightNodeInSector(MS_tdxHandleToMSLight _hMSLight);
extern CPA_EXPORT void fn_vMSLightSetLightNodeInSector(MS_tdxHandleToMSLight _hMSLight,SECT_tdxHandleOfElementLstDNMLights _hLightNode);
/* 0x00416220 */
extern CPA_EXPORT unsigned char fn_bMSLightGetLocalLight(MS_tdxHandleToMSLight h_MSLight);
extern CPA_EXPORT void fn_vMSLightSetLocalLight(MS_tdxHandleToMSLight h_MSLight,unsigned char ucLocalLight);
extern CPA_EXPORT unsigned char fn_bMSLightGetOnlyLocalLight(MS_tdxHandleToMSLight h_MSLight);
extern CPA_EXPORT void fn_vMSLightSetOnlyLocalLight(MS_tdxHandleToMSLight h_MSLight,unsigned char ucOnlyLocalLight);
struct HIE_tdstSuperObject_;
/* 0x00416370 */
extern CPA_EXPORT MTH_tdxReal fn_xComputeAngleOfPerso(struct HIE_tdstSuperObject_ *p_SuperObjPerso);
/* 0x00416DB0 */
extern CPA_EXPORT struct GLI_tdstLight_ *HIE_fn_hGetSuperObjectLight(struct HIE_tdstSuperObject_ *p_SuperObjPerso);

/* 0x00416D40 */
extern CPA_EXPORT unsigned char fn_ucGetNumberOfRLIFromCharacter (struct HIE_tdstSuperObject_ *hSprObj, unsigned char *p_ucIndex1, unsigned char *p_ucIndex2, MTH_tdxReal *p_xPercent) ;

#endif
