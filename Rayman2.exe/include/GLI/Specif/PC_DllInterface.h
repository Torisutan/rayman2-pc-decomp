#ifndef __GLI_SPECIF_PC_DLLINTERFACE_H__
#define __GLI_SPECIF_PC_DLLINTERFACE_H__

/* 0x00504840 */
extern void (*GLI_DRV_g_xInitDriver)(void *hWnd, unsigned long ulFullScreen, unsigned long ulWidth,
    unsigned long ulHeight, unsigned long ulBpp);

#define GLI_tdhDriver				HMODULE
#define GLI_tdpfnDriverProc			FARPROC

#define GLI_PC_M_hLoadDriver(szDllPath)            LoadLibraryA(szDllPath)
#define GLI_PC_M_pfnGetDriverProc(hDriver, szName) GetProcAddress((hDriver), (szName))

void          __cdecl GLI_fn_vDrawMirror(int bDetected); /* 0x00422000 */

void __cdecl GLI_vWrite16bBitmapToBackBuffer(void *p_vBuffer, long lPitch, long lHeight,
                                                   long lArg4, long lArg5, long lArg6, long lArg7);

#define GLI_PC_C_ulDrvCapsRefreshRateDefaulted  0x40

#endif
