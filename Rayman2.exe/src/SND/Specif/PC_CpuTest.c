#include <stddef.h>
#include <string.h>

#include "SND/SND.h"
#include "SND/SND_globals.h"

/* 0x0045B430 */
void SND_pc_fn_vProbeCpu(long *p_lHasCpuid, long *p_lHasMMX)
{
    __asm
    {
        pushfd
        mov     esi, p_lHasCpuid
        mov     edi, p_lHasMMX
        pop     eax
        mov     ebx, eax
        xor     eax, 0x200000
        push    eax
        popfd
        pushfd
        pop     eax
        push    ebx
        popfd
        and     eax, 0x200000
        and     ebx, 0x200000
        cmp     eax, ebx
        jnz     l_HasCpuid
        mov     dword ptr [esi], 0
        mov     dword ptr [edi], 0
        jmp     l_Done
    l_HasCpuid:
        mov     dword ptr [esi], 1
        mov     eax, 1
        _emit   0x0f
        _emit   0xa2
        test    edx, 0x800000
        jnz     l_HasMMX
        mov     dword ptr [edi], 0
        jmp     l_Done
    l_HasMMX:
        mov     dword ptr [edi], 1
    l_Done:
    }
}

/* 0x0045B490 */
SndBool __stdcall SND_fn_bTestSnd_Pentium(void)
{
    long lHasCpuid;
    long lHasMMX;

    SND_pc_fn_vProbeCpu(&lHasCpuid, &lHasMMX);
    return lHasCpuid;
}

/* 0x0045B4B0 */
SndBool __stdcall SND_fn_bTestSnd_MMX(void)
{
    long lHasCpuid;
    long lHasMMX;

    SND_pc_fn_vProbeCpu(&lHasCpuid, &lHasMMX);
    if (lHasCpuid && lHasMMX)
        return 1;
    return 0;
}

/* 0x0045B4F0 */
SndBool __stdcall SND_fn_bTestSnd_WinMM(SND_pc_tdstWaveFormat *p_stFormat)
{
    unsigned long a_ulFormatBits[12];
    SND_pc_tdstDeviceCaps stCaps;
    long          lRateIndex;

    a_ulFormatBits[0]  = SND_pc_C_ulFormat1M08;
    a_ulFormatBits[1]  = SND_pc_C_ulFormat1S08;
    a_ulFormatBits[2]  = SND_pc_C_ulFormat1M16;
    a_ulFormatBits[3]  = SND_pc_C_ulFormat1S16;
    a_ulFormatBits[4]  = SND_pc_C_ulFormat2M08;
    a_ulFormatBits[5]  = SND_pc_C_ulFormat2S08;
    a_ulFormatBits[6]  = SND_pc_C_ulFormat2M16;
    a_ulFormatBits[7]  = SND_pc_C_ulFormat2S16;
    a_ulFormatBits[8]  = SND_pc_C_ulFormat4M08;
    a_ulFormatBits[9]  = SND_pc_C_ulFormat4S08;
    a_ulFormatBits[10] = SND_pc_C_ulFormat4M16;
    a_ulFormatBits[11] = SND_pc_C_ulFormat4S16;
    if (SND_pc_M_ulGetDeviceCaps(&stCaps) == 0)
    {
        if (p_stFormat->nSamplesPerSec <= 11025)
            lRateIndex = 0;
        else
            lRateIndex = (p_stFormat->nSamplesPerSec > 22050) ? 8 : 4;
        if (a_ulFormatBits[lRateIndex + (p_stFormat->nChannels - 1) + ((p_stFormat->wBitsPerSample >> 3) - 1) * 2]
            & stCaps.dwFormats)
            return 1;
    }
    return 0;
}

/* 0x0045B5C0 */
SndBool __stdcall SND_fn_bTestSnd_Win32(void)
{
    SND_pc_tdstOsVersion stVersion;

    memset(&stVersion, 0, sizeof(stVersion));
    stVersion.dwOSVersionInfoSize = sizeof(stVersion);
    SND_pc_M_bGetOsVersion(&stVersion);
    return stVersion.dwPlatformId != SND_pc_C_ulPlatformWin32s;
}

/* 0x0045B600 */
SndBool __stdcall SND_fn_bTestSnd_WinNT(void)
{
    SND_pc_tdstOsVersion stVersion;

    memset(&stVersion, 0, sizeof(stVersion));
    stVersion.dwOSVersionInfoSize = sizeof(stVersion);
    SND_pc_M_bGetOsVersion(&stVersion);
    return stVersion.dwPlatformId == SND_pc_C_ulPlatformWin32NT;
}
