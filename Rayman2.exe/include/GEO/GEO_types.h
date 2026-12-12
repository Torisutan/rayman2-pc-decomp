#pragma once

#include "ACP/ACP_types.h"
#include "GMT/GMT_types.h"
#include "MTH/MTH_types.h"
#include "MTH/MTH2D.h"
#include "POS/POS_types.h"

#include "COL/OctreeGO.h"

#include "GEO/GeoObj.h"

static inline MTH3D_tdstVector *GEO_fn_pGetCenterPointOfBoundingSphere(GEO_tdxHandleToBoundingSphere _h)
    { return &_h->stCenterPoint; }
static inline MTH_tdxReal GEO_fn_xGetRadiusOfBoundingSphere(GEO_tdxHandleToBoundingSphere _h)
    { return _h->xRadius; }
static inline MTH3D_tdstVector *GEO_fn_pGetMinPointOfParallelBox(GEO_tdxHandleToParallelBox _h)
    { return &_h->stMinPoint; }
static inline MTH3D_tdstVector *GEO_fn_pGetMaxPointOfParallelBox(GEO_tdxHandleToParallelBox _h)
    { return &_h->stMaxPoint; }

void GEO_vTurnLookAt(
    GEO_tdstGeometricObject  *p_stObj,
    void                     *hVpt,
    POS_tdstCompletePosition *p_stCurrentMatrix);
