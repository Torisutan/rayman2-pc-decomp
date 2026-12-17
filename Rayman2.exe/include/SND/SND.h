#pragma once

#ifdef WIN32
#include <windows.h>
#endif

#ifndef SND_CALL
#if !defined(GAMECONSOLE) || defined(WIN95) || defined(WIN32)
#define SND_CALL WINAPI
#else
#define SND_CALL
#endif
#endif

#include "SND/sndtype.h"

#ifndef abss
#include <stdlib.h>
#define abss(a) abs(a)
#endif

#include "SND/sound3D.h"

void __cdecl SND_fn_vPauseAllSnd(void);
void __cdecl SND_fn_vResumeAllSnd(void);
void __cdecl SND_fn_vReleaseDriverSnd(void);
void __cdecl SND_fn_vRestoreDriverSnd(void);

void __stdcall SND_fn_vReleaseDriverCD(void);
void SND_CALL SND_fn_vReleaseDriverMidi(void);
void SND_CALL SND_fn_vReleaseDriverSxd(void);
void __stdcall SND_fn_vRestoreDriverCD(void);
void SND_CALL SND_fn_vRestoreDriverMidi(void);
void SND_CALL SND_fn_vRestoreDriverSxd(void);

void SND_CALL SND_fn_vPauseSnd(long voie);
void SND_CALL SND_fn_vResumeSnd(long voie);
void __cdecl   SND_fn_vPauseTransitionSnd(long voice);
void __cdecl   SND_fn_vResumeTransitionSnd(long voice);

void SND_CALL SND_fn_vPauseTransitionSxd(long voice);
void SND_CALL SND_fn_vResumeTransitionSxd(long voice);
void SND_CALL SND_fn_vPauseTransitionMidi(long voice);
void SND_CALL SND_fn_vResumeTransitionMidi(long voice);

void SND_CALL SND_fn_vPauseSxd(long voice_sxd);
void SND_CALL SND_fn_vResumeSxd(long voice_sxd);
void SND_CALL SND_fn_vPauseMidi(long voice_sxd);
void SND_CALL SND_fn_vResumeMidi(long voice_sxd);
void __stdcall SND_fn_vPauseCD(long voice_sxd);
void __stdcall SND_fn_vResumeCD(long voice_sxd);

void SND_CALL SND_fn_vStopSxd(long voice_sxd);
void SND_CALL SND_fn_vStopMidi(long voice_sxd);
void __stdcall SND_fn_vStopCD(long voice_sxd);
int  SND_CALL SND_fn_bTestIsPlayingSxd(long voice_sxd);
int  SND_CALL SND_fn_bTestIsPlayingMidi(long voice_sxd);
int  __stdcall SND_fn_bTestIsPlayingCD(long voice_sxd);

struct _SoundParam;
int  SND_CALL SND_fn_bSetParamSxd (long voice_sxd, struct _SoundParam *par);
int  SND_CALL SND_fn_bSetParamMidi(long voice_sxd, struct _SoundParam *par);
int  __stdcall SND_fn_bSetParamCD  (long voice_sxd, struct _SoundParam *par);
long SND_CALL SND_fn_rGetPosSxd   (long voice_sxd);
long SND_CALL SND_fn_rGetPosMidi  (long voice_sxd);
long __stdcall SND_fn_rGetPosCD    (long voice_sxd);

int     __stdcall SND_fn_iInitCD(void *pInitStruct);
void    __stdcall SND_fn_vDesInitCD(void);
void    __stdcall SND_fn_vSynchroCD(void);
SndBool __stdcall SND_fn_bLoadResBinaryCd(tdstBlockResourceDisk *disk,tdstBlockResourceMem *mem,char *pDataBloc);
long    __stdcall SND_pc_fn_lPlayCD(tduRefRes res,struct _SoundParam *par,long prio,SND_td_pfn_vSoundCallback fn_callback,long par_callback);
int     __stdcall SND_fn_iInitRecord(void *pInitStruct);
void    __stdcall SND_fn_vDesInitRecord(void);
SndBool __stdcall SND_fn_bSetResourceStaticVolumeSxd(long a, long b);
SndBool __stdcall SND_fn_bSetResourceStaticVolumeMidi(long a, long b);
SndBool __stdcall SND_fn_bSetResourceStaticVolumeCD(long a, long b);
void    __stdcall SND_pc_fn_vNopStd4(long a);
SndBool __stdcall SND_fn_bCanFreeDataMPEG(void);
SndBool __stdcall SND_fn_bCanFreeDataADPCM(void);

void SND_CALL SND_fn_vPauseSwitch(long voice);
void SND_CALL SND_fn_vResumeSwitch(long voice);
void SND_CALL SND_fn_vPauseRandom(long voice);
void SND_CALL SND_fn_vResumeRandom(long voice);
void SND_CALL SND_fn_vPauseTheme(long canal);
void SND_CALL SND_fn_vResumeTheme(long canal);

void SND_CALL SND_fn_vPauseSeq(long voice);
void SND_CALL SND_fn_vResumeSeq(long voice);

struct _SoundParam;
int  SND_CALL SND_fn_bSetParamSnd(long voie, struct _SoundParam *par);
int  __cdecl   SND_fn_bTestIsPlayingSnd(long voie);
void SND_CALL SND_fn_vStopSnd(long voie);
long SND_CALL SND_fn_rGetPosSnd(long voie);
void __cdecl   desassocie_snd(long voice);
void __cdecl   invalidate_ptrvalid_snd(long voice);

void SND_CALL SND_fn_vStopSwitch(long voice);
int  SND_CALL SND_fn_bTestIsPlayingSwitch(long voice);
long SND_CALL SND_fn_rGetPosSwitch(long voice);
void SND_CALL SND_fn_vStopRandom(long voice);
int  SND_CALL SND_fn_bTestIsPlayingRandom(long voice);
long SND_CALL SND_fn_rGetPosRandom(long voice);

int  SND_CALL SND_fn_bTestIsPlayingTheme(long canal);

struct _SoundParam;
int  SND_CALL SND_fn_bSetParamSwitch(long voice, struct _SoundParam *par);

void __cdecl SND_fn_vCopySoundParam(struct _SoundParam *pDest,
                                    struct _SoundParam *pSrc);

long __cdecl fn_lGetVolumeForType(long type);
long __cdecl fn_lGetVolumeForObject(long indice, long type);
void __cdecl set_SwitchParam(long indice, long type,
                             struct _SoundParam *pstSoundParam);

/* 0x00451FB0 */
long __cdecl SND_pc_fn_lCallTypeSubTableSlot6(long objectid, long lTypeSwitch, long objecttype);

/* 0x00458210 */
void __cdecl SND_fn_vSetMicroParamSnd(long sndId, MicroParam *par);

/* 0x00452510 */
void __cdecl get_param_objet2(long indice,long type,SND_tduRefEvt evt,struct _SoundParam* param,SndReal deTune,struct _SoundParam* pstPreFilledParam);

/* 0x004520A0 */
void __cdecl fill_pre_filled_param(long key,long indice,long type,struct _SoundParam* pstPreFilledParam);

/* 0x00452780 */
void __cdecl get_param_objet(long key,long indice,long type,SND_tduRefEvt evt,struct _SoundParam* param,SndReal deTune);

SndVector __cdecl fn_vComputeRelToAbsCoord(SndVector stBase, SndVector stCoef,
    SndVector stAxisX, SndVector stAxisY, SndVector stAxisZ);
void __cdecl get_RollOff(long indice, long type,
                         struct _SoundParam *pstSoundParam);
void __cdecl GetMicroParam(long id,MicroParam *par);

#include "SND/sndreal.h"
unsigned char SND_CALL SND_fn_ucDistanceToVolume(SndReal dist);
SndReal SND_CALL SND_fn_rDopplerPitch(SndVector *src_pos,SndVector *src_vit,SndVector *mic_pos,SndVector *mic_vit);
SndReal SND_CALL SND_fn_rPseudoNormeVectorSnd(SndVector *v);
SndReal SND_CALL SND_fn_rScalaireVectorSnd(SndVector *v1,SndVector *v2);

SndReal SND_CALL SND_fn_rPseudoScalaireNormeVectorSnd(SndVector *v1,SndVector *v2);
void SND_CALL SND_fn_vGetDefaultRollOff(RollOffParam *rolloff);
unsigned char SND_CALL SND_fn_ucDistanceToVolumeEx(SndReal dist,RollOffParam* rolloff);
void SND_CALL SND_fn_vSetDopplerFactor(SndReal factor);
unsigned char SND_CALL SND_fn_ucPositionToPan(SndVector *src, SndVector *mic,
                                               SndVector *mic_nor, SndVector *mic_tan);
unsigned char SND_CALL SND_fn_ucPositionToDolby(SndVector *src, SndVector *mic,
                                                 SndVector *mic_nor);

/* 0x00452D50 */
long __cdecl SND_fn_lSendRequestChannelSound(long lPcExtra,long indice,long type,SND_tduRefEvt evt,long prio,void *proc);

/* 0x00451E20 */
void __cdecl stop_un_son_objet(long indice,long type,SND_tduRefEvt evt);
void __cdecl stop_all_son_objet(long indice, long type);

/* 0x004527D0 */
SndReal __cdecl fn_rGetDeTune(SND_tduRefEvt evt);
void __cdecl SND_fn_vSetEffectSnd(int iIdEffect);

void __cdecl fnSetLastEventForSoundObjectType(long type, struct _SND_tdstBlockEvent *evt);
void __cdecl fn_vChangeVolumeForType(long type, long lNewVolume);
int  SND_CALL SND_fn_iGetNumberOfBanks(void);

/* 0x00453370 */
void __cdecl fn_vResetVolumeForObject(long indice, long type);
void __cdecl fn_vChangeVolumeForObject(long indice, long type, long lNewVolume);

void __cdecl SND_fn_vSetRollOffFunctionForTypeSound(long type,td_pfn_bRetRollOffFactor fct);
/* 0x004535D0 */
void __cdecl SND_fn_vSetInfoForTypeSound(long type,td_pfn_vCopyString fct);
/* 0x00453600 */
void __cdecl SND_fn_vGetInfoForObjectSound(long id, long type, char *str, long size_ptr);
/* 0x00403290 */
void __cdecl SND_PrintUsedStaticMemory(void);
/* 0x00453330 */
void __cdecl SND_fn_vSetRetMicroSound(tdstAllRetMicroSound *ptrfct);
void __cdecl fn_vUpdateTypeObjectSoundInfos(tdstAllRetObjectSound *ptrfct,
                                            tdstAllRetObjectSound *new_ptrfct);

void __stdcall SND_fn_vInitThreadSnd(void);                        /* 0x00454A00 */
void __stdcall SND_fn_vDesInitThreadSnd(void);                     /* 0x00454A40 */
void __stdcall SND_fn_vMouchardThreadsnd(char *szFile, long lLine);/* 0x00454A70 */
void __stdcall SND_pc_fn_vMouchardErrorDisplay(char *szFile, long lLine); /* 0x00454AA0 */
void __stdcall SND_fn_vEnterCriticalSectionThreadSnd_(void);       /* 0x00454AD0 */
int  __stdcall SND_fn_bTryToEnterCriticalSectionThreadSnd(void);   /* 0x00454B70 */
int  __stdcall SND_fn_bEnterCriticalSectionForDriverThreadSnd(void); /* 0x00454D30 */
void __stdcall SND_fn_vQuitCriticalSectionThreadSnd(void);         /* 0x00454C20 */
void __stdcall SND_fn_vWaitForValueThreadSnd(unsigned long *p_ulValue,
                                             unsigned long ulExpected); /* 0x00454C40 */
void __cdecl   SND_pc_fn_vInitErrorDisplayCs(void);                /* 0x00454C80 */
void __cdecl   SND_pc_fn_vDesInitErrorDisplayCs(void);             /* 0x00454CA0 */
void __stdcall SND_fn_vEnterCriticalSectionForErrorDisplay(void);  /* 0x00454CE0 */
void __stdcall SND_fn_vQuitCriticalSectionForErrorDisplay(void);   /* 0x00454D10 */

SndBool __stdcall SND_pc_fn_bNop0(void);                       /* 0x00454F30 */
#ifdef WIN32
void __cdecl SND_pc_fn_vLoadCanFreeDataMPEG(HMODULE hModule);  /* 0x00455D80 */
void __cdecl SND_pc_fn_vLoadSxdProcs(HMODULE hModule);         /* 0x00455DC0 */
void __cdecl SND_pc_fn_vLoadRecordProcs(HMODULE hModule);      /* 0x00456700 */
void __cdecl SND_pc_fn_vLoadMidiCdProcs(HMODULE hModule);      /* 0x004568C0 */
void __cdecl SND_pc_fn_vLoadDbgProcs(HMODULE hModule);         /* 0x00457040 */
void __cdecl SND_pc_fn_vLoadCanFreeDataADPCM(HMODULE hModule); /* 0x00457470 */

extern HMODULE SND_pc_hModuleSxd;      /* 0x004B88D8 */
extern HMODULE SND_pc_hModuleCd;       /* 0x004B88DC */
extern HMODULE SND_pc_hModuleMpeg;     /* 0x004B88E0 */
extern HMODULE SND_pc_hModuleDbg;      /* 0x004B88E4 */
extern HMODULE SND_pc_hModuleAdpcm;    /* 0x004B88E8 */
extern HMODULE SND_pc_hModuleRecord;   /* 0x004B88EC */
#endif
void __cdecl SND_pc_fn_vLoadSxdDistances(RollOffParam *p_stRollOff);   /* 0x00458B60 */
void __cdecl SND_pc_fn_vLoadDriversFromIni(long *plAppInfo);   /* 0x00458CB0 */
void __cdecl SND_pc_fn_vFreeDriverDlls(void);                  /* 0x00459360 */
SndBool __stdcall SND_fn_bTestSnd_Win32(void);                 /* 0x0045B5C0 */

void __cdecl   SND_fn_vCheckMemory(void);   /* 0x403290 */

void SND_fn_vUpdateLastError(unsigned long ulChannelId, unsigned short uwErrNum,
                             long lDebugData, unsigned char ucOpenInfoWindow,
                             unsigned char ucStopForDebug, char *message);     /* 0x00451540 */
