#pragma once

/* 0x0042c8a0 */
void __cdecl GLI_xSerialProjection(void *p_stCam,
                                    long  lNbOfVertex,
                                    float *p_stSource,
                                    float *p_stDest);

/* 0x0042c7d0 */
void __cdecl GLI_xSerialProjectionNoTrans(void  *p_stCam,
                                           long   lNbOfVertex,
                                           float *p_stSource,
                                           float *p_stDest);

struct GLI_tdstAligned3DVector_;
struct GLI_tdstInternalGlobalValuesFor3dEngine_;

void __cdecl GLI_PC_fn_vDotVertexArrayWithVector(long lNbOfValues, struct GLI_tdstAligned3DVector_ *p_stSrc, float *p_xDst, float *p_xVec);
void GLI_PC_vTransformPointsByObject(long lCount, float *p_xSrc, float *p_xDst, void *p_stObj);
void __cdecl GLI_PC_fn_vTransformObjectVerticesClipped(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals);
void __cdecl GLI_PC_fn_vTransformObjectVerticesSinusClipped(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals);
void __cdecl GLI_PC_fn_vTransformObjectVertices(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals);
void __cdecl GLI_PC_fn_vTransformObjectVerticesSinus(struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals);
