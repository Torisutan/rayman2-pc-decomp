#define D_GameGlobals
#include "MMG/SNA.h"
#include "GAM/GameEng.h"
#include "GAM/GAM_globals.h"
#include "GAM/ObjType.h"
#include "GAM/GAM_PC_session.h"

unsigned char SNA_PC_g_ucMemorySnapshot;    /* 0x005116EC */

/* 0x0049f080 */
HANDLE g_hWnd_storage = (HANDLE)-1;

/* 0x004A1234 */
float GAM_PC_g_xParticuleRate = 1.0f;

/* 0x004A6A90 */
unsigned long GAM_g_ulQuitFlag;

long          GAM_g_lCurrentFrameSave;           /* 0x004A6AE8 */
unsigned long GAM_PC_g_ulActualizeClockHookGate; /* 0x004A7084 */

#include "GAM/GAM_types.h"
GAM_tdstEngineStructure g_stEngineStructure;

SND_tduRefEvt g_stBeginMapSoundEvent;           /* 0x005013CC */
ACP_tdxBool g_bBeginMapSoundEventFlag = FALSE;  /* 0x004A6ACC */
