#ifndef __GAMSAVE_H__
#define __GAMSAVE_H__

#include "cpa_expt.h"

/* 0x004103F0 */
extern CPA_EXPORT unsigned char fn_bPlayerSaveGameGeneral(char *_szFileName);
/* 0x00410400 */
extern CPA_EXPORT unsigned char fn_bLevelSaveGameItSelf(char *_szFileName);

extern CPA_EXPORT unsigned char fn_bLoadLevelSaveGameAfterLoadLevel(void);

/* 0x004104A0 */
unsigned char __cdecl GAM_PC_fn_bDeleteSaveSlot(unsigned int uSlot);

/* 0x00410870 */
extern CPA_EXPORT unsigned char fn_bSaveGameInSlot(unsigned long _ulSlotId);
extern CPA_EXPORT unsigned char fn_bLoadGameFromSlot(unsigned long _ulSlotId);

unsigned char __cdecl GAM_PC_fn_ucErasePrepSaveSlot(unsigned long ulSlotId);
unsigned long __cdecl GAM_PC_fn_ulEraseSaveSlotDir(long lSlotIndex);
/* 0x00410A80 */
unsigned char __cdecl GAM_PC_fn_ucSortSaveSlotsByDate(void);

/* 0x0049F8D4 */
extern unsigned char GAM_g_ucSaveGameBeforeChangeLevel;

#endif
