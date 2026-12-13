#include "GLI/matstack.h"
#include "GLI/GLI_globals.h"
#include "POS/POS_types.h"

#include <stddef.h>

/* 0x005048A0 */
static POS_tdstCompletePosition GLI_PC_gs_astMatrixStack[100];
static long                     GLI_PC_gs_lMatrixStackDepth;
#define GLI_PC_g_pstMatrixStack    (GLI_PC_gs_astMatrixStack)
#define GLI_PC_g_lMatrixStackDepth (GLI_PC_gs_lMatrixStackDepth)

void __cdecl GLI_xInitMatrixStack(void)
{
    POS_tdstCompletePosition *p;
    int                       i;

    p = GLI_PC_g_pstMatrixStack;
    for (i = 0; i < 100; i++) {
        p->stTranslationVectorPriv.xX = 0.0f;
        p->stTranslationVectorPriv.xY = 0.0f;
        p->stTranslationVectorPriv.xZ = 0.0f;
        p->stRotationMatrixPriv.stCol_0.xX = 1.0f;
        p->stRotationMatrixPriv.stCol_0.xY = 0.0f;
        p->stRotationMatrixPriv.stCol_0.xZ = 0.0f;
        p->stRotationMatrixPriv.stCol_1.xX = 0.0f;
        p->stRotationMatrixPriv.stCol_1.xY = 1.0f;
        p->stRotationMatrixPriv.stCol_1.xZ = 0.0f;
        p->stRotationMatrixPriv.stCol_2.xX = 0.0f;
        p->stRotationMatrixPriv.stCol_2.xY = 0.0f;
        p->stRotationMatrixPriv.stCol_2.xZ = 1.0f;
        p->stTransformMatrixPriv.stCol_0.xX = 1.0f;
        p->stTransformMatrixPriv.stCol_0.xY = 0.0f;
        p->stTransformMatrixPriv.stCol_0.xZ = 0.0f;
        p->stTransformMatrixPriv.stCol_1.xX = 0.0f;
        p->stTransformMatrixPriv.stCol_1.xY = 1.0f;
        p->stTransformMatrixPriv.stCol_1.xZ = 0.0f;
        p->stTransformMatrixPriv.stCol_2.xX = 0.0f;
        p->stTransformMatrixPriv.stCol_2.xY = 0.0f;
        p->stTransformMatrixPriv.stCol_2.xZ = 1.0f;
        p->ulType = 1;                                    /* 0x42c226 */
        p++;
    }
    /* 0x00506b00 */
    GLI_PC_g_lMatrixStackDepth = 1;
    GLI_g_p_stCurrentMatrix = GLI_PC_g_pstMatrixStack;
}
