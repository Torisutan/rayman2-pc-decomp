#ifndef SND_SNDPLAY_H
#define SND_SNDPLAY_H

#include "SND/sndparam_pc.h"

long SND_fn_lPlaySnd(tduRefRes num_res,SoundParam* par,long prio,SND_td_pfn_vSoundCallback fn_callback,long par_callback,SndBool* active);
SndBool SND_CALL SND_fn_bSetParamSnd(long voie,SoundParam* par);
SndBool SND_fn_bTestIsPlayingSnd(long voie);
void SND_CALL SND_fn_vStopSnd(long voie);
void SND_CALL SND_fn_vPauseSnd(long voie);
void SND_CALL SND_fn_vResumeSnd(long voie);

SndReal SND_CALL SND_fn_rGetPosSnd(long voice);

void SND_fn_vSetDopplerFactorSnd(SndReal factor);

int SND_fn_iInitSnd(SND_tdstInitStruct *pInitStruct);

void SND_fn_vDesInitSnd(void);

long SND_fn_lCreateMicroSnd(MicroParam* par);

SndBool SND_fn_bLoadResBinarySnd(tdstBlockResourceDisk *disk,tdstBlockResourceMem *mem,char *pDataBloc);

void SND_fn_vUnLoadResSnd(tdstBlockResourceMem* mem);
void SND_fn_vStopBeforeUnLoadResSnd(tdstBlockResourceMem* mem);

void SND_fn_vStopTransitionSnd(long voice);
void SND_fn_vPauseTransitionSnd(long voice);
void SND_fn_vResumeTransitionSnd(long voice);

void SND_fn_vSynchroSnd();

#endif
