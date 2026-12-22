#ifndef __FIL_SPECIF_PC_INI_H__
#define __FIL_SPECIF_PC_INI_H__

#define FIL_PC_M_ulGetProfileString(szSection, szKey, szDefault, szOut, ulSize, szIniPath) \
    GetPrivateProfileStringA((szSection), (szKey), (szDefault), (szOut), (ulSize), (szIniPath))
#define FIL_PC_M_bWriteProfileString(szSection, szKey, szValue, szIniPath) \
    WritePrivateProfileStringA((szSection), (szKey), (szValue), (szIniPath))

#define FIL_PC_M_ulGetTempPath(ulSize, szOut) GetTempPathA((ulSize), (szOut))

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

#endif
