#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#ifdef WIN32
#include <windows.h>

#endif
extern CRITICAL_SECTION g_csMmg;

#include "MMG/CpaMmg.h"

#ifdef __cplusplus
}
#endif
