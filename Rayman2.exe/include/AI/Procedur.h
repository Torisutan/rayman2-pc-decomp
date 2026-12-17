#if !defined(__PROCEDUR_H__)
#define __PROCEDUR_H__

#include "AI/Specif/AIOption.h"

#if !defined(OPTIMIZED_COMMAND)
void fn_vInitProcedureEntries(void);
#endif

extern signed char g_cJoystickXmin;
extern signed char g_cJoystickXmax;
extern signed char g_cJoystickYmin;
extern signed char g_cJoystickYmax;
extern signed char IPT_g_cJoystickXcenter;
extern signed char IPT_g_cJoystickYcenter;

#endif
