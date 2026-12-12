#pragma once

typedef struct ZDX_tdstCollSet_ ZDX_tdstCollSet;

struct tdstEngineObject_;
void __cdecl fn_vCollSetAlloc(struct tdstEngineObject_ *p_stObject);
void __cdecl fn_vCollSetCopyClone(struct tdstEngineObject_ *_p_stObjectDest,
                                      struct tdstEngineObject_ *_p_stObjectSrc);
#include "GAM/Collisio.h"
