#include <string.h>
#include "GAM/GAM_types.h"
#include "SND/SND.h"

#include "GAM/GAM_globals.h"
#include "POS/POS_types.h"

#include "DNM/DNM.h"

#include "GAM/Always.h"
#include "GAM/Actions/MSSound.h"
#include "SCT/Sector.h"
#include "GAM/Actions/SectInfo.h"

#include "GAM/Micros.h"

void *GAM_ga_pstBlockEventSlotMemory[GAM_C_NBLOCKEVENTSLOTNUMBER];
/* 0x0040A180 */
long __cdecl RetObjetSonoreSwitchAnim(long indice, long toto);

#define GAM_g_hMainCharacterSO_ML   GAM_PC_g_hMainCharacterSO

#include "SCT/SectExt.h"
#include "GAM/Actions/MS_Micro.h"
#include "MTH/MTH_Real.h"
#include "SND/sndreal.h"

#include "SND/sndldbin.h"

#define GAM_C_NB_RET_OBJECT_SOUND_SLOTS 13

long RetObjetSonoreXMusic(long indice)
{
	return 0;
}

long RetObjetSonoreYMusic(long indice)
{
	return 0;
}

long RetObjetSonoreZMusic(long indice)
{
	return 0;
}

long RetObjetSonoreVXMusic(long indice)
{
	return 0;
}

long RetObjetSonoreVYMusic(long indice)
{
	return 0;
}

long RetObjetSonoreVZMusic(long indice)
{
	return 0;
}

/* 0x00455060 */
unsigned char RetObjetSonoreREVERBMusic(long indice)
{
        return 0;
}

long RetObjetSonoreSwitchMusic(long indice,long toto)
{
	return 0;
}

#define SIF_C_MATERIAL_INFO   1
#define SIF_C_NB_INFO_TYPES   2

#define GAM_C_WOT_ulGround    0x00000001UL
#define GAM_C_WOT_ulWall      0x00000004UL
#define GAM_C_WOT_ulCeiling   0x00000010UL

#include "GMT/GmtFunct.h"

/* 0x00409F50 */
long __cdecl RetObjetSonoreXAnim(long indice)
{
    MTH3D_tdstVector stPos;
    POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix((HIE_tdxHandleToSuperObject)indice), &stPos);
    return (long)M_Fixed1616ToRealSnd(MTH_M_xRealToFixed16_16(stPos.xX));
}
long __cdecl RetObjetSonoreYAnim(long indice)
{
    MTH3D_tdstVector stPos;
    POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix((HIE_tdxHandleToSuperObject)indice), &stPos);
    return (long)M_Fixed1616ToRealSnd(MTH_M_xRealToFixed16_16(stPos.xY));
}
long __cdecl RetObjetSonoreZAnim(long indice)
{
    MTH3D_tdstVector stPos;
    POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix((HIE_tdxHandleToSuperObject)indice), &stPos);
    return (long)M_Fixed1616ToRealSnd(MTH_M_xRealToFixed16_16(stPos.xZ));
}
/* 0x00409FE0 */
long __cdecl RetObjetSonoreVXAnim(long indice)
{
    DNM_tdstDynamics *p_stDynamics;

    MTH3D_tdstVector stVertex;

    if( !M_GetMSHandle((HIE_tdxHandleToSuperObject)indice,Dynam) )
       return 0;
    if((p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle((HIE_tdxHandleToSuperObject)indice,Dynam))) == NULL)
		return 0;

	MTH3D_M_vCopyVector(&stVertex, DNM_M_pDynamicsGetPreviousSpeed(p_stDynamics));

    return (long)M_Fixed1616ToRealSnd(MTH_M_xRealToFixed16_16(stVertex.xX));
}
long __cdecl RetObjetSonoreVYAnim(long indice)
{
    DNM_tdstDynamics *p_stDynamics;

    MTH3D_tdstVector stVertex;

    if( !M_GetMSHandle((HIE_tdxHandleToSuperObject)indice,Dynam) )
       return 0;
    if((p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle((HIE_tdxHandleToSuperObject)indice,Dynam))) == NULL)
		return 0;

	MTH3D_M_vCopyVector(&stVertex, DNM_M_pDynamicsGetPreviousSpeed(p_stDynamics));

    return (long)M_Fixed1616ToRealSnd(MTH_M_xRealToFixed16_16(stVertex.xY));
}
long __cdecl RetObjetSonoreVZAnim(long indice)
{
    DNM_tdstDynamics *p_stDynamics;

    MTH3D_tdstVector stVertex;

    if( !M_GetMSHandle((HIE_tdxHandleToSuperObject)indice,Dynam) )
       return 0;
    if((p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle((HIE_tdxHandleToSuperObject)indice,Dynam))) == NULL)
		return 0;

	MTH3D_M_vCopyVector(&stVertex, DNM_M_pDynamicsGetPreviousSpeed(p_stDynamics));

	return (long)M_Fixed1616ToRealSnd(MTH_M_xRealToFixed16_16(stVertex.xZ));
}

unsigned char RetObjetSonoreREVERBAnim(long indice)
{
        return 0;
}

/* 0x0040A0A0 */
void __cdecl RetObjetSonoreExtraCoefAnim(long indice, SND_tduRefEvt evt, long *pitch, long *pan, long *vol)
{
    DNM_tdstDynamics *p_stDynamics;
    MTH3D_tdstVector stVertex;
    long rTmpPitch, rTmpVol, rTmpPan;

    rTmpPitch = C_SNDREAL_0;
    for (; pitch && rTmpPitch == C_SNDREAL_0;)
    {
        if (!M_GetMSHandle((HIE_tdstSuperObject *)indice, Dynam))
        {
            *pitch = C_SNDREAL_0;
            break;
        }
        if ((p_stDynamics = fn_p_stDynamGetDynamics(M_GetMSHandle((HIE_tdstSuperObject *)indice, Dynam))) == NULL)
        {
            *pitch = C_SNDREAL_0;
            break;
        }

        MTH3D_M_vCopyVector(&stVertex, DNM_M_pDynamicsGetPreviousSpeed(p_stDynamics));

        rTmpPitch = M_Fixed1616ToRealSnd(MTH_M_xRealToFixed16_16(MTH3D_M_xNormVector(&stVertex)));

        if (rTmpPitch > M_DoubleToRealSnd(200.0))
            rTmpPitch = M_DoubleToRealSnd(200.0);
        else
            if (rTmpPitch < M_DoubleToRealSnd(0.1))
                rTmpPitch = M_DoubleToRealSnd(0.1);
        *pitch = rTmpPitch >> 7;
    }

    rTmpVol = C_SNDREAL_0;
    for (; vol && rTmpVol ==  C_SNDREAL_0;)
    {

        rTmpVol = C_SNDREAL_1;

        if (rTmpVol > M_DoubleToRealSnd(127.0))
            rTmpVol = M_DoubleToRealSnd(127.0);
        else
            if (rTmpVol < C_SNDREAL_0)
                break;
        *vol = rTmpVol;
    }

    rTmpPan = C_SNDREAL_0;
    for (; pan && rTmpPan ==  C_SNDREAL_0;)
    {

        rTmpPan = C_SNDREAL_1;

        if (rTmpPan > M_DoubleToRealSnd(127.0))
            rTmpPan = M_DoubleToRealSnd(127.0);
        else
            if (rTmpPan < C_SNDREAL_0)
                break;
        *pan = rTmpPan;
    }
}

/* 0x0040A180 */
long __cdecl RetObjetSonoreSwitchAnim(long indice, long toto)
{
    long eTypeId = toto;
    HIE_tdstSuperObject *hCharacter;

    hCharacter = (HIE_tdstSuperObject *)indice;
    switch (eTypeId)
    {

    case SIF_C_MATERIAL_INFO:
        {
            DNM_tdstReport   *p_stReport;
            DNM_tdstDynamics *p_stDynamics;
            unsigned long     ulSurfState;
            DNM_tdstObstacle *p_stObstacle;
            GMT_tdxHandleToGameMaterial hGMT;

            if (M_GetMSHandle(hCharacter, Dynam))
            {
                p_stDynamics = (DNM_tdstDynamics *)fn_p_stDynamGetDynamics(
                    M_GetMSHandle(hCharacter, Dynam));
                if (!p_stDynamics)
                    return 0;
                p_stReport = DNM_M_p_stDynamicsGetReport(p_stDynamics);
                ulSurfState = DNM_M_ulReportGetSurfaceState(p_stReport);

                if (DNM_M_bDynamicsIsGi(p_stDynamics) && (ulSurfState & GAM_C_WOT_ulCeiling))
                {
                    p_stObstacle = DNM_M_p_stReportGetCeil(p_stReport);
                    hGMT = DNM_M_hObstacleGetCollidedMaterial(p_stObstacle);
                    if (hGMT)
                        return (long)GMT_fn_hGetSoundMaterial(hGMT);
                    else
                        return 0;
                }

                else if (DNM_M_bDynamicsIsClimb(p_stDynamics) && (ulSurfState & GAM_C_WOT_ulWall))
                {
                    p_stObstacle = DNM_M_p_stReportGetWall(p_stReport);
                    hGMT = DNM_M_hObstacleGetCollidedMaterial(p_stObstacle);
                    if (hGMT)
                        return (long)GMT_fn_hGetSoundMaterial(hGMT);
                    else
                        return 0;
                }

                else if (ulSurfState & GAM_C_WOT_ulGround)
                {
                    p_stObstacle = DNM_M_p_stReportGetGround(p_stReport);
                    hGMT = DNM_M_hObstacleGetCollidedMaterial(p_stObstacle);
                    if (hGMT)
                        return (long)GMT_fn_hGetSoundMaterial(hGMT);
                    else
                        return 0;
                }
                else
                    return 0;
            }
            else
            {
                return 0;
            }
        }
        break;
    case SIF_C_NB_INFO_TYPES:
        return 0;
        break;
    default:
        return 0;
        break;
    }
}
/* 0x0040A1F0 */
long __cdecl RetObjetSonoreLinkAnim(long objet, long micro)
{
    HIE_tdstSuperObject *hObjectSector;
    HIE_tdstSuperObject *hSuperObj;
    HIE_tdstSuperObject *hMicroSector;
    SECT_tdxHandleOfElementLstSoundInteraction hSoundList;
    unsigned long ulI;

    hObjectSector = fn_h_SectInfoGetCurrentSector(
        M_GetMSHandle((HIE_tdstSuperObject *)objet, SectInfo));
    hSuperObj = M_GetSuperObject(fn_hReturnHandleMicroFromIndex(micro));

    if ((void *)objet == GAM_g_hMainCharacterSO_ML)
        return 1;

    hMicroSector = fn_h_SectInfoGetCurrentSector(
        M_GetMSHandle(hSuperObj, SectInfo));
    if (hObjectSector == hMicroSector)
        return 1;

    SECT_M_ForEachSoundNodeInSoundInteractionList(hMicroSector, hSoundList, ulI)
    {
        if (SECT_GetSectorInSoundList(hSoundList) == hObjectSector)
            return (SCT_fn_lGetVolumeInSoundList(hSoundList) != C_MSMicro_MinVolume);
    }
    return 1;
}
/* 0x0040A280 */
void __cdecl RetObjetInfoAnim(HIE_tdstSuperObject *hObj, char *pszBuffer, int iSize)
{
    struct tdstEngineObject_ *p_stEngine;

    if (hObj == (void *)-1)
    {
        strncpy(pszBuffer, "Ghost Object", iSize);
        return;
    }
    p_stEngine = (struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(hObj);
    strncpy(pszBuffer, "Perso:", iSize);
    if (hObj->ulTypeOfLinkedObject == HIE_C_ulActor)
    {
        if (!fn_ucIsAnAlwaysObject(p_stEngine))
        {
            if (p_stEngine->h_Brain != NULL)
                strncat(pszBuffer, "", iSize - strlen(pszBuffer));
            else
                strncat(pszBuffer, "no intelligence", iSize - strlen(pszBuffer));
        }
        else
        {
            strncat(pszBuffer, "Always", iSize - strlen(pszBuffer));
        }
    }
}
/* 0x0040A350 */
void __cdecl RetObjetSonoreExtraCoefMusic(long indice, SND_tduRefEvt evt,
                                          long *pitch, long *pan, long *vol)
{
    struct tdstEngineObject_ *p_stEngineMicro;
    MTH3D_tdstVector stMicroPosition;

    (void)indice; (void)evt; (void)pitch; (void)pan;
    if (vol == NULL)
        return;
    p_stEngineMicro = fn_p_stGetFirstEngineObjectInMicroList();
    if (p_stEngineMicro != NULL && p_stEngineMicro->h_3dData != NULL)
    {
        struct HIE_tdstSuperObject_ *hSO = M_GetSuperObject(p_stEngineMicro);
        POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hSO), &stMicroPosition);
    }
    *vol = C_SNDREAL_1;
}

void RetObjetInfoMusic(long obj, char *str, long size_str)
{
    strncpy(str, "music ???", size_str);
}
void RetObjetInfoMenu(long obj, char *str, long size_str)
{
    strncpy(str, "menu ???", size_str);
}

/* 0x0040a3e0 */
void __cdecl fn_lInitSoundForAnim(void)
{
    tdstAllRetObjectSound st_pfnRetObjectSound;

    memset(&st_pfnRetObjectSound,0,sizeof(st_pfnRetObjectSound));
    st_pfnRetObjectSound.X = RetObjetSonoreXAnim;
    st_pfnRetObjectSound.Y = RetObjetSonoreYAnim;
    st_pfnRetObjectSound.Z = RetObjetSonoreZAnim;
    st_pfnRetObjectSound.VX = RetObjetSonoreVXAnim;
    st_pfnRetObjectSound.VY = RetObjetSonoreVYAnim;
    st_pfnRetObjectSound.VZ = RetObjetSonoreVZAnim;
    st_pfnRetObjectSound.REVERB = RetObjetSonoreREVERBAnim;
    st_pfnRetObjectSound.ExtraCoef = RetObjetSonoreExtraCoefAnim;
    st_pfnRetObjectSound.Switch = RetObjetSonoreSwitchAnim;
    st_pfnRetObjectSound.MicroLink = RetObjetSonoreLinkAnim;

    GAM_g_lSoundVolumeLineSound=SND_fn_lAddVolumeLineSound();
    GAM_g_lSoundObjectTypeAnim = SND_fn_lAddObjectTypeSound2(&st_pfnRetObjectSound,GAM_g_lSoundVolumeLineSound);
    SND_fn_vSetInfoForTypeSound(GAM_g_lSoundObjectTypeAnim,(td_pfn_vCopyString)RetObjetInfoAnim);

    memset(&st_pfnRetObjectSound,0,sizeof(st_pfnRetObjectSound));

    st_pfnRetObjectSound.X = RetObjetSonoreXMusic;
    st_pfnRetObjectSound.Y = RetObjetSonoreYMusic;
    st_pfnRetObjectSound.Z = RetObjetSonoreZMusic;
    st_pfnRetObjectSound.VX = RetObjetSonoreVXMusic;
    st_pfnRetObjectSound.VY = RetObjetSonoreVYMusic;
    st_pfnRetObjectSound.VZ = RetObjetSonoreVZMusic;
    st_pfnRetObjectSound.REVERB = RetObjetSonoreREVERBMusic;
    st_pfnRetObjectSound.ExtraCoef = RetObjetSonoreExtraCoefMusic;
    st_pfnRetObjectSound.Switch = RetObjetSonoreSwitchMusic;
    st_pfnRetObjectSound.MicroLink = (td_pfn_bRetSoundLink)SND_fn_bCanSetOptions;

    GAM_g_lSoundVolumeLineMusic=SND_fn_lAddVolumeLineSound();
    GAM_g_lSoundObjectTypeMusic = SND_fn_lAddObjectTypeSound2(&st_pfnRetObjectSound,GAM_g_lSoundVolumeLineMusic);
    SND_fn_vSetInfoForTypeSound(GAM_g_lSoundObjectTypeMusic,RetObjetInfoMusic);

    memset(&st_pfnRetObjectSound,0,sizeof(st_pfnRetObjectSound));

    st_pfnRetObjectSound.X = RetObjetSonoreXMusic;
    st_pfnRetObjectSound.Y = RetObjetSonoreYMusic;
    st_pfnRetObjectSound.Z = RetObjetSonoreZMusic;
    st_pfnRetObjectSound.VX = RetObjetSonoreVXMusic;
    st_pfnRetObjectSound.VY = RetObjetSonoreVYMusic;
    st_pfnRetObjectSound.VZ = RetObjetSonoreVZMusic;
    st_pfnRetObjectSound.REVERB = RetObjetSonoreREVERBMusic;
    st_pfnRetObjectSound.ExtraCoef = RetObjetSonoreExtraCoefMusic;
    st_pfnRetObjectSound.Switch = RetObjetSonoreSwitchMusic;
    st_pfnRetObjectSound.MicroLink = (td_pfn_bRetSoundLink)SND_fn_bCanSetOptions;

    GAM_g_lSoundObjectTypeMenu = SND_fn_lAddObjectTypeSound2(&st_pfnRetObjectSound,GAM_g_lSoundVolumeLineSound);
    SND_fn_vSetInfoForTypeSound(GAM_g_lSoundObjectTypeMenu,RetObjetInfoMenu);

    SND_fn_vSetRollOffFunctionForTypeSound(GAM_g_lSoundObjectTypeAnim,fn_bRetRollOffFactor);

    memset (GAM_ga_pstBlockEventSlotMemory , 0 ,GAM_C_NBLOCKEVENTSLOTNUMBER * sizeof(void *));
}

/* 0x0040A5A0 */
void GAM_fn_lSaveBlockEventSlotMemory(struct _SND_tdstBlockEvent *_p_stBlockEvent,unsigned long _ulIndex)
{
    GAM_ga_pstBlockEventSlotMemory[_ulIndex] = _p_stBlockEvent;
}

/* 0x0040A5B0 */
struct _SND_tdstBlockEvent *GAM_p_stGetBlockEventSlotMemory(unsigned long _ulIndex)
{
    return GAM_ga_pstBlockEventSlotMemory[_ulIndex];
}
