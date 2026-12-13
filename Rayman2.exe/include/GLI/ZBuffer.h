#ifndef ZBUFFER_H
#define ZBUFFER_H

#ifdef __cplusplus
extern "C" {
#endif

#include "cpa_expt.h"

extern CPA_EXPORT void GLI_ClearZBufferRegion(long lXStart,long lXEnd,long lYStart,long lYEnd);

#ifdef __cplusplus
};
#endif
#endif
