#if !defined __GLI_TEX_H__
#define __GLI_TEX_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include "cpa_expt.h"

#define TEX_C_QNORMAL       20
#define TEX_C_QHIGH         30
#define TEX_C_QLOW          10

#define TEX_C_NO_MIPMAPPING 1
#define TEX_C_BILINEAR      2
#define TEX_C_TRILINEAR     3

#define GLI_C_lCylingU                   1
#define GLI_C_lCylingV                   2
#define GLI_C_lCylingUV                  3

#define GLI_C_lMirrorU	                 4
#define GLI_C_lMirrorV	                 8
#define GLI_C_lMirrorUV	                12
#define GLI_C_lSpecialMirrorForShadow   16

#define C_lMaxNumberOfTexture 1024
#define GLI_TEXIsUnallocated 0xC0DE0005

/* 0x0042D1A0 */
struct GLI_tdstTexture_;
extern CPA_EXPORT void              TEX_vSetTextureQualityLevel     (struct GLI_tdstTexture_ *p_stTexture , char ucTextQuality);
extern CPA_EXPORT unsigned char     TEX_ucGetTextureQualityLevel    (struct GLI_tdstTexture_ *p_stTexture);

/* 0x004250C0 */
void GLI_vIniTextRead( void );

/* 0x00423610 */
void TEX_SetNameOfBinaryFile(unsigned char *p_ucBinaryFile);

#ifdef __cplusplus
}
#endif

#endif
