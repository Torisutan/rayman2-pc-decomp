#ifndef GAM_STRUCTUR_ENGMODE_H
#define GAM_STRUCTUR_ENGMODE_H

#include "TMR/TMR.h"

#define C_NumberOfCounter 16

enum
{
 IM_Normal,
 IM_Commands,
 IM_NumberOfMode
};

enum
{
 DFM_DisplayAll       = 0xff,
 DFM_DisplayHitPoints = 0x01,
 DFM_DisplayGameSave  = 0x02,
 DFM_DisplayNothing   = 0x00,
 DFM_NumberOfMode
};

typedef struct tdstLanguageStructure_
{
	char	szLanguageCode[20];
	char	szLanguageText[20];
}tdstLanguageStructure;

#define M_ulGetUsefulDeltaTimeInMilliSeconds(stTimer) ((stTimer).ulUsefulDeltaTime)

#define M_xGetUsefulDeltaTimeInSeconds(stTimer)\
	(MTH_M_xDiv(MTH_M_xLongToReal(stTimer.ulUsefulDeltaTime),\
				MTH_M_xLongToReal(1000)))

#define M_xGetFrameLength(stTimer) ((stTimer).xFrameLength)

#define _MAX_NAME_LEVEL		30

#define C_CamModeNormal 0
#define C_CamModeLook	1

#endif
