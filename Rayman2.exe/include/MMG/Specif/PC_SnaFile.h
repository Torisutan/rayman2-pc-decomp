#ifndef __MMG_SPECIF_PC_SNAFILE_H__
#define __MMG_SPECIF_PC_SNAFILE_H__

#include "MMG/Specif/PC_Stub.h"

typedef HANDLE SNA_PC_tdhFile;

#define SNA_PC_C_hInvalidFile           INVALID_HANDLE_VALUE
#define SNA_PC_C_ulAccessRead           GENERIC_READ
#define SNA_PC_C_ulAccessWrite          GENERIC_WRITE
#define SNA_PC_C_ulOpenExisting         OPEN_EXISTING
#define SNA_PC_C_ulCreateAlways         CREATE_ALWAYS
#define SNA_PC_C_ulAttributeNormal      FILE_ATTRIBUTE_NORMAL
#define SNA_PC_C_ulAttributeReadOnly    FILE_ATTRIBUTE_READONLY
#define SNA_PC_C_ulSeekBegin            FILE_BEGIN
#define SNA_PC_C_ulSeekCurrent          FILE_CURRENT
#define SNA_PC_C_ulSeekEnd              FILE_END

#define SNA_PC_M_hOpenFile(szPath, ulAccess, ulCreation, ulFlags) \
    CreateFileA((szPath), (ulAccess), 0, NULL, (ulCreation), (ulFlags), NULL)
#define SNA_PC_M_bReadFile(hFile, p_vBuffer, ulBytes, p_ulRead) \
    ReadFile((hFile), (p_vBuffer), (ulBytes), (p_ulRead), NULL)
#define SNA_PC_M_ulSeekFile(hFile, lDistance, ulOrigin) \
    SetFilePointer((hFile), (lDistance), NULL, (ulOrigin))
#define SNA_PC_M_bCloseFile(hFile) CloseHandle(hFile)
#define SNA_PC_M_ulGetFileAttributes(szPath) GetFileAttributesA(szPath)
#define SNA_PC_M_bSetFileAttributes(szPath, ulAttributes) SetFileAttributesA((szPath), (ulAttributes))

/* 0x0044E750 */
__inline BOOL __stdcall SNA_PC_fn_bReadFile(HANDLE hFile, LPVOID lpBuffer, DWORD dwToRead,
                                            LPDWORD lpRead, LPOVERLAPPED lpOverlapped)
{
    unsigned char *p_ucStub;
    BOOL bResult;

    p_ucStub = MMG_PC_fn_p_ucRandomSlot();
    MMG_PC_M_vWriteStub(p_ucStub, MMG_PC_C_ImpReadFile, 0x50, 0xC3);
    MMG_PC_fn_bFlushInstructionCache(MMG_PC_fn_hGetCurrentProcess(), &MMG_PC_g_uLcgPool, MMG_PC_C_PoolSize);
    bResult = ((BOOL (__stdcall *)(HANDLE, LPVOID, DWORD, LPDWORD, LPOVERLAPPED))p_ucStub)(
        hFile, lpBuffer, dwToRead, lpRead, lpOverlapped);
    MMG_PC_M_vScrubStub(p_ucStub);
    return bResult;
}

/* 0x0044F220 */
__inline HANDLE __stdcall SNA_PC_fn_hCreateFileA(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode,
                                                 LPSECURITY_ATTRIBUTES lpSecurityAttributes,
                                                 DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes,
                                                 HANDLE hTemplateFile)
{
    unsigned char *p_ucStub;
    long lSlot;
    HANDLE hResult;

    lSlot = MMG_PC_fn_lRandom(MMG_PC_C_PoolSlots);
    p_ucStub = &MMG_PC_g_uLcgPool.a_ucCode[lSlot];
    MMG_PC_M_vWriteStub(p_ucStub, MMG_PC_C_ImpCreateFileA, 0xFF, 0xE0);
    MMG_PC_fn_bFlushInstructionCache(MMG_PC_fn_hGetCurrentProcess(), &MMG_PC_g_uLcgPool, MMG_PC_C_PoolSize);
    hResult = ((HANDLE (__stdcall *)(LPCSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE))p_ucStub)(
        lpFileName, dwDesiredAccess, dwShareMode, lpSecurityAttributes, dwCreationDisposition,
        dwFlagsAndAttributes, hTemplateFile);
    MMG_PC_M_vScrubStub(p_ucStub);
    return hResult;
}

/* 0x0044F380 */
__inline DWORD __stdcall SNA_PC_fn_dwSetFilePointer(HANDLE hFile, LONG lDistanceToMove,
                                                    PLONG lpDistanceToMoveHigh, DWORD dwMoveMethod)
{
    unsigned char *p_ucStub;
    long lSlot;
    DWORD dwResult;

    lSlot = MMG_PC_fn_lRandom(MMG_PC_C_PoolSlots);
    p_ucStub = &MMG_PC_g_uLcgPool.a_ucCode[lSlot];
    MMG_PC_M_vWriteStub(p_ucStub, MMG_PC_C_ImpSetFilePointer, 0x50, 0xC3);
    MMG_PC_fn_bFlushInstructionCache(MMG_PC_fn_hGetCurrentProcess(), &MMG_PC_g_uLcgPool, MMG_PC_C_PoolSize);
    dwResult = ((DWORD (__stdcall *)(HANDLE, LONG, PLONG, DWORD))p_ucStub)(
        hFile, lDistanceToMove, lpDistanceToMoveHigh, dwMoveMethod);
    MMG_PC_M_vScrubStub(p_ucStub);
    return dwResult;
}

#endif
