#if !defined(__TYPEPTR_H__)
#define __TYPEPTR_H__

#include "SPO/HieHand.h"

typedef unsigned char tducActionReturn;

typedef struct tdstNodeInterpret_ *(*tdp_fn_p_stMetaActionInitFunctionPtr)(HIE_tdxHandleToSuperObject, struct tdstNodeInterpret_ *);

typedef tducActionReturn (*tdp_fn_ucMetaActionFunctionPtr)(HIE_tdxHandleToSuperObject p_SuperObjPerso);

#endif
