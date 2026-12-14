#pragma once

#include "GLI/PixFmt.h"

int  __cdecl GLI_PC_fn_lSumSizeOfLoadedTextures(void);
void __cdecl GLI_PC_fn_vResetAllTexturesToFullSize(void);
unsigned long __cdecl GLI_PC_fn_vTrackMaxTextureBytes(void);                                            /* 0x0042C720 */

/* 0x0042c250 */
struct GLI_tdstTexture_;
unsigned long __cdecl GLI_PC_ulVerifyTextureIsReallyAlpha(struct GLI_tdstTexture_ *p_stTexture);

/* 0x0042C280 */
struct GLI_PC_tdstTexelPackSrc;
void __cdecl GLI_PC_fn_vCompressTex565(struct GLI_PC_tdstTexelPackSrc *p_st, unsigned long *pulOut);
void __cdecl GLI_PC_fn_vPackColourKeyTexels(struct GLI_PC_tdstTexelPackSrc *p_st, unsigned long *pulOut);
void __cdecl GLI_PC_fn_vCompressTex4444(struct GLI_PC_tdstTexelPackSrc *p_st, unsigned long *pulOut);
void __cdecl GLI_PC_fn_vCompressTex1555(struct GLI_PC_tdstTexelPackSrc *p_st, unsigned long *pulOut);
