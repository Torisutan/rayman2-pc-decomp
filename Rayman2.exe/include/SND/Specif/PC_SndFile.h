#ifndef __SND_PC_SNDFILE_H__
#define __SND_PC_SNDFILE_H__

#define SND_PC_C_iMaxDataDirectory  0x10
#define SND_PC_C_iMaxPathLength     0x100

#define SND_PC_M_hOpenFile(szName,ulAccess)				CreateFileA((szName),(ulAccess),FILE_SHARE_READ,NULL,OPEN_EXISTING,0,NULL)

#define SND_PC_M_bReadFile(hFile,pvDst,ulNb,p_ulRead)	ReadFile((hFile),(pvDst),(ulNb),(p_ulRead),NULL)

#define SND_PC_M_bWriteFile(hFile,pvSrc,ulNb,p_ulDone)	WriteFile((hFile),(pvSrc),(ulNb),(p_ulDone),NULL)

#define SND_PC_M_ulSeekFile(hFile,ulOffset,ulOrigin)	SetFilePointer((hFile),(ulOffset),NULL,(ulOrigin))

#define SND_PC_M_ulGetFileSize(hFile)					GetFileSize((hFile),NULL)

#define SND_PC_M_bCloseFile(hFile)						CloseHandle(hFile)

#define SND_PC_M_bSetCurrentDirectory(szDir)			SetCurrentDirectoryA(szDir)

#define SND_PC_M_ulGetCurrentDirectory(szDir,ulMax)		GetCurrentDirectoryA((ulMax),(szDir))

#define SND_PC_M_ulGetLastError()						GetLastError()

#define SND_PC_M_ulFormatErrorText(ulErr,pp_szText)		FormatMessageA(0x1100,NULL,(ulErr),0x400,(LPSTR)(pp_szText),0,NULL)

#define SND_PC_M_vFreeErrorText(szText)					LocalFree(szText)

#endif
