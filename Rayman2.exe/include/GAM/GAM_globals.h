#pragma once

#ifdef WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#include "SPO/HieHand.h"

/* 0x0049f080 */
extern HANDLE g_hWnd_storage;
#define g_hWnd (&g_hWnd_storage)

#include "GAM/Header.h"

EXTERN unsigned char GAM_g_ucRefreshUi;
/* 0x005010E8 */
extern struct GLI_PC_stProgressUi GAM_PC_g_stUiSurface;

typedef long GAM_globals_h_knob0;
EXTERN long GAM_g_lSoundObjectTypeMenu;
EXTERN unsigned long PLA_g_ulMaxOccupationOfSupObjHeap;
EXTERN unsigned long g_Randomhandle;
EXTERN unsigned long PLA_g_ulMaxOccupationOfChannels;
EXTERN float TFMT_g_xFallbackScale;

#include "GAM/Header.h"

EXTERN long GAM_g_lSoundVolumeLineSound;
EXTERN long GAM_g_lSoundVolumeLineMusic;
EXTERN void * CAM_g_hOldTargetedPerso;

#include "GAM/Header.h"

EXTERN unsigned char GAM_g_ucIsEdInGhostMode;

#include "GAM/Header.h"

EXTERN void *gp_stLight;

#include "GAM/Header.h"

#include "GAM/ia_dnm.h"

#include "GAM/Header.h"

EXTERN long GAM_g_lSoundObjectTypeMusic;
EXTERN long GAM_g_lSoundObjectTypeAnim;

#include "GAM/Header.h"
EXTERN unsigned char GAM_g_bInGameMenu;

#include "GAM/Header.h"
EXTERN char GAM_g_aszCmdLine[260];
#define GAM_g_szCmdLine (GAM_g_aszCmdLine)

#include "acp_opfi.h"
#if defined(D_GameGlobals)
char g_cCDROM;
#endif

#include "GAM/Header.h"
EXTERN float GAM_PC_g_xParticuleRate;

#include "GAM/Header.h"
EXTERN char g_cIsLevelOk;   /* 0x00500371 */
EXTERN unsigned char SNA_PC_g_ucMemDescSnapshot;

#include "GAM/Header.h"
EXTERN unsigned long SNA_PC_g_eFileCurrentlyOpened;

#include "GAM/Header.h"
EXTERN HIE_tdxHandleToSuperObject gp_stActualWorld;

#include "GAM/Header.h"
EXTERN HIE_tdxHandleToSuperObject g_hLoadedSuperObjectRoot;

#include "GAM/Header.h"

#include "GAM/Header.h"
typedef struct GAM_PC_tdstMapLinkPos_
{
    long                                 lSubMapNumber;
    struct POS_stCompletePosition    *p_stPosition;
    struct GAM_PC_tdstMapLinkPos_       *p_stNext;
} GAM_PC_tdstMapLinkPos;
EXTERN GAM_PC_tdstMapLinkPos *GAM_PC_g_p_stMapLinkPosList;
/* 0x00412BA0 */
struct POS_stCompletePosition *__cdecl GAM_PC_fn_p_stFindMapLinkPos(long lSubMap, long lEntry);

#include "GAM/Header.h"
EXTERN unsigned char GAM_g_ucHLMMemoryBlock;

EXTERN struct SNA_PC_tdstStream_ GAM_PC_g_stExternalCtrlFile;   /* 0x005116C0 */
