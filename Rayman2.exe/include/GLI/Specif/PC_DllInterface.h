#ifndef __GLI_SPECIF_PC_DLLINTERFACE_H__
#define __GLI_SPECIF_PC_DLLINTERFACE_H__

/* 0x00504840 */
extern void (*GLI_DRV_g_xInitDriver)(void *hWnd, unsigned long ulFullScreen, unsigned long ulWidth,
    unsigned long ulHeight, unsigned long ulBpp);

#define GLI_tdhDriver				HMODULE
#define GLI_tdpfnDriverProc			FARPROC

#define GLI_PC_M_hLoadDriver(szDllPath)            LoadLibraryA(szDllPath)
#define GLI_PC_M_pfnGetDriverProc(hDriver, szName) GetProcAddress((hDriver), (szName))

#endif
