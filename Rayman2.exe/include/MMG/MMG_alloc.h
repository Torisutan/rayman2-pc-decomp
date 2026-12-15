#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#ifdef WIN32
#include <windows.h>

#endif
extern CRITICAL_SECTION g_csMmg;

#include "MMG/CpaMmg.h"

#ifdef __cplusplus
}
#endif
