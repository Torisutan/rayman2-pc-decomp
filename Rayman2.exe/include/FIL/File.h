#pragma once

#include <stdint.h>
#include <stdio.h>
#include "FIL/FIL_Pub.h"

#define FIL_PC_tdhFind                              HANDLE
#define FIL_PC_tdstFindData                         WIN32_FIND_DATAA
#define FIL_PC_C_hInvalidFind                       INVALID_HANDLE_VALUE
#define FIL_PC_M_hFindFirstFile(szPattern, p_stData) FindFirstFileA((szPattern), (p_stData))
#define FIL_PC_M_bFindNextFile(hFind, p_stData)     FindNextFileA((hFind), (p_stData))
#define FIL_PC_M_bFindClose(hFind)                  FindClose(hFind)
#define FIL_PC_M_bFindIsDirectory(p_stData)         (((p_stData)->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0)
#define FIL_PC_M_szFindName(p_stData)               ((p_stData)->cFileName)
#define FIL_PC_M_bCopyFile(szSrc, szDst, bFailIfExists) CopyFileA((szSrc), (szDst), (bFailIfExists))
#define FIL_PC_M_bDeleteFile(szPath)                DeleteFileA(szPath)
#define FIL_PC_M_bRemoveDirectory(szPath)           RemoveDirectoryA(szPath)
#define FIL_PC_M_ulGetCurrentDirectory(ulSize, szOut) GetCurrentDirectoryA((ulSize), (szOut))
#define FIL_PC_M_bSetCurrentDirectory(szPath)       SetCurrentDirectoryA(szPath)

/* 0x00492fc0 */
long __cdecl fn_lCheckForFileinAVI(FILE *pFile,
                              const char *szSectionName,
                              const char *szExtension);

/* 0x00493820 */
void __cdecl FIL_vFillCacheFromFile(struct FIL_tdstFileInConcatFile_ *hHandleToFile);

#define FIL_PATH_BUFFER_SIZE  0x104
#define FIL_PATH_BUFFER_COUNT 11
extern char FIL_g_aaszPathRegistry[FIL_PATH_BUFFER_COUNT][FIL_PATH_BUFFER_SIZE];
#define FIL_PATH_BUFFER(i) (FIL_g_aaszPathRegistry[i])

/* 0x004A68EC */
extern unsigned char FIL_g_ucFILModuleId;

/* 0x00492860 */
void FIL_PC_fn_vInitTempPath(void);

void  __cdecl FIL_PC_fn_vSetSoundDir(char *szDirectory);   /* 0x00492650 */
char *__cdecl FIL_PC_fn_szGetSoundDir(void);           /* 0x00492680 */
void  __cdecl FIL_PC_fn_vSetDataDir(char *szDirectory);    /* 0x00492690 */
char *__cdecl FIL_PC_fn_szGetDataDir(void);            /* 0x004926c0 */

void  __cdecl FIL_PC_fn_vSetDirectoryOfSaveGame(char *szDirectory);  char *__cdecl FIL_PC_fn_szGetDirectoryOfSaveGame(void);  /* 0x4face8 */
void  __cdecl FIL_PC_fn_vSetDirectoryOfWorld(char *szDirectory);                                                            /* 0x4fadec */
void  __cdecl FIL_PC_fn_vSetDirectoryOfLevels(char *szDirectory);    char *__cdecl fn_szGetLevelsDataPath(void);    /* 0x4faef0 */
void  __cdecl FIL_PC_fn_vSetSecondDirectoryOfSound(char *szDirectory);                                                    /* 0x4faff4 */
void  __cdecl FIL_PC_fn_vSetDirectoryOfSound(char *szDirectory);                                                            /* 0x4fb0f8 */
void  __cdecl FIL_PC_fn_vSetDirectoryOfVignettes(char *szDirectory); char *__cdecl FIL_PC_fn_szGetDirectoryOfVignettes(void); /* 0x4fb300 */
void  __cdecl FIL_PC_fn_vSetDirectoryOfOptions(char *szDirectory);   char *__cdecl FIL_PC_fn_szGetDirectoryOfOptions(void);   /* 0x4fb404 */
char *__cdecl FIL_PC_fn_szGetTempPath(void);                                                                            /* 0x4fb508 */
