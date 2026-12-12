#ifndef __FON_FonPub_h__
#define __FON_FonPub_h__

#include "cpa_expt.h"

typedef long FON_tdxHandleOfText;
#define FON_C_xInvalidTextHandle ((FON_tdxHandleOfText) (-1))

extern CPA_EXPORT void FON_fn_vInitFonts(void);

extern CPA_EXPORT void FON_fn_vDesInitFonts(void);

extern CPA_EXPORT void FON_fn_vFirstInitFONMemory(unsigned long _ulFontTextMemorySize);
extern CPA_EXPORT void FON_fn_vDesinitFONMemory(void);

#endif
