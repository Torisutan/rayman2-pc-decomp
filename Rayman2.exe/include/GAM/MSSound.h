#ifndef RAYMAN2_GAM_MSSOUND_H
#define RAYMAN2_GAM_MSSOUND_H

#include "cpa_expt.h"
#include "SND/sndtype.h"

#if defined(D_MSSound_StructureDefine)
struct tdstMSSound_
{
    RollOffParam stRollOff;

};
#endif

typedef struct tdstMSSound_ * MS_tdxHandleToMSSound;

extern CPA_EXPORT SndReal fn_xMSSoundGetSaturationDistance(MS_tdxHandleToMSSound h_MSSound);
extern CPA_EXPORT void fn_vMSSoundSetSaturationDistance(MS_tdxHandleToMSSound h_MSSound,SndReal _xSaturationDistance);    /* 0x0042DB20 */
extern CPA_EXPORT SndReal fn_xMSSoundGetBackGroundDistance(MS_tdxHandleToMSSound h_MSSound);
extern CPA_EXPORT void fn_vMSSoundSetBackGroundDistance(MS_tdxHandleToMSSound h_MSSound,SndReal _xBackGroundDistance);    /* 0x0042DE40 */
/* 0x00415930 */
struct _RollOffParam;
int __cdecl fn_bRetRollOffFactor(long _lObj, struct _RollOffParam *_p_stRolloff);

#endif
