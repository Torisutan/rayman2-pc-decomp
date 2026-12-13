#ifndef GLI_MATSTACK_H
#define GLI_MATSTACK_H

#ifdef __cplusplus
extern "C" {
#endif

#include "cpa_expt.h"

#if !defined(U64) && !defined(NITRO)

extern CPA_EXPORT void
GLI_xInitMatrixStack ( void ) ;

#endif

#ifdef __cplusplus
};
#endif

#endif
