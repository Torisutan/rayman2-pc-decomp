#include "GLI/Cache.h"
#include "GLI/Texture.h"
#include "GLI/GLI_globals.h"
#include "FIL/File.h"
#include "GAM/GAM_globals.h"
#include <string.h>
#include <stdio.h>

/* 0x004A06C0 */
static const char GLI_CD_szInsertMsg[] = "Please insert the CD";

#include "ERM/CpaError.h"
#include "GLI/Init_Gli.h"
#include "GLI/misc_trivial.h"

long GLI_PC_g_lTexturesMemMode = 6;   /* 0x004a077c */

void __cdecl GLI_PC_fn_vParseTexturesMemIni(char *szValue)
{
    if (!_stricmp(szValue, "Vram"))
        GLI_PC_g_lTexturesMemMode = 0;
    else if (!_stricmp(szValue, "Vram+"))
        GLI_PC_g_lTexturesMemMode = 1;
    else if (!_stricmp(szValue, "Vram4"))
        GLI_PC_g_lTexturesMemMode = 2;
    else if (!_stricmp(szValue, "Vram8"))
        GLI_PC_g_lTexturesMemMode = 3;
    else if (!_stricmp(szValue, "Agp"))
        GLI_PC_g_lTexturesMemMode = 6;
    else if (!_stricmp(szValue, "Agp4"))
        GLI_PC_g_lTexturesMemMode = 4;
    else if (!_stricmp(szValue, "Agp8"))
        GLI_PC_g_lTexturesMemMode = 5;
    else
        GLI_PC_g_lTexturesMemMode = 6;
}

long __cdecl GLI_PC_fn_lGetTexturesMemMode(void)
{
    return GLI_PC_g_lTexturesMemMode;
}

/* 0x00424fe0 */
void __cdecl GLI_PC_fn_vSetCurrentTextureMemoryChannel(unsigned char ucChannel)
{
    GLI_PC_g_ulCurrentTextureMemoryChannel = ucChannel;
}

/* 0x00424FF0 */
void __cdecl GLI_PC_fn_vUnloadTexturesOfKey(unsigned char ucChannel)
{
    GLI_PC_fn_vUnLoadTexturesViaSlot();
    GLI_PC_fn_vReleaseTextureSlotsOfKey(ucChannel);
}

long __cdecl GLI_PC_fn_lGetLodLevelFromSize(long lSize)
{
    if (lSize > 0x2000)
        return 13;
    if (lSize > 0x1000)
        return 12;
    if (lSize > 0x800)
        return 11;
    if (lSize > 0x400)
        return 10;
    if (lSize > 0x200)
        return 9;
    if (lSize > 0x100)
        return 8;
    if (lSize > 0x80)
        return 7;
    if (lSize > 0x40)
        return 6;
    if (lSize > 0x20)
        return 5;
    if (lSize > 0x10)
        return 4;
    if (lSize > 0x8)
        return 3;
    if (lSize > 0x4)
        return 2;
    return (lSize > 2);
}

void __cdecl GLI_PC_fn_vEmptyTextureCache(void)
{
    GLI_PC_fn_vResetTextureSlotTables();
    GLI_gs_lNumberOfTextureToCreate = 0;
}
void __cdecl GLI_fn_vOpenBigFileTextures(char *p_szArchivePath)
{
    char szOriginalPath[256];

    GLI_g_hConcatTexturesFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
    if (GLI_g_hConcatTexturesFile == NULL) {

        strcpy(szOriginalPath, p_szArchivePath);

        sprintf(p_szArchivePath, "%c\\\\%s",
                (int)g_cCDROM, szOriginalPath);

        GLI_g_hConcatTexturesFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
        while (GLI_g_hConcatTexturesFile == NULL) {
            int iResult = Erm_fn_iMessageBox(
                (char *)GLI_CD_szInsertMsg,
                (char *)GLI_CD_szInsertMsg,
                0x40035);
            if (iResult == 2) {
                GLI_FatalExitOrSleep();
            }
            GLI_g_hConcatTexturesFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
        }

        strcpy(p_szArchivePath, szOriginalPath);
    }
}

/* 0x004251b0 */
void __cdecl GLI_fn_vCloseBigFileTextures(void)
{
    FIL_fn_vCloseConcatFile(&GLI_g_hConcatTexturesFile);  /* 0x00493590 */
}
