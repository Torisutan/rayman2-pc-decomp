#include "GLI/cpu_timer.h"
#include "TMR/TMR_globals.h"
#include "GLI/timer_sub2.h"
#include "GLI/int64_arithmetic.h"

#include <string.h>
#include "ERM/CpaError.h"
#include "TMR/errTmr.h"

__declspec(dllimport) DWORD __stdcall timeGetTime(void);

unsigned long __cdecl fn_ulTimerTickPerSecond(short sChannel)
{
    int iCh = (int)sChannel;
    LARGE_INTEGER liFreq;
    BOOL bOk;

    switch (iCh) {
    case 2:
        if (TMR_PC_fn_bIsTscUsableForVendor() != 0) {
            return TMR_PC_fn_ulCalibrateTscFreq();
        }
        return 0ul;
    case 1:
        bOk = QueryPerformanceFrequency(&liFreq);
        return (bOk == 1) ? (unsigned long)liFreq.LowPart : 0ul;
    case 0:
        TMR_PC_fn_vSetupTimerPeriod();
        return 1000ul;
    default:
        return 0ul;
    }
}

unsigned long __cdecl fn_ulTimerEventTickPerSecond(short channel)
{
    unsigned long ulFreq;
    switch (channel) {
    case 0:
        TMR_PC_fn_vSetupTimerPeriod();
        return 1000ul;
    case 1:
        ulFreq = 0;
        break;
    case 2:
        ulFreq = 0;
        break;
    default:
        return 0ul;
    }

    return ulFreq;
}

void __cdecl fn_vTimerGetCounter(short channel, void *p_vTarget)
{

    switch (channel) {
    case 0:
        {
            stTimerCount *pCount = (stTimerCount *)p_vTarget;
            pCount->m_ulLowPart  = timeGetTime();
            pCount->m_ulHighPart = 0;
        }
        break;
    case 1:
        QueryPerformanceCounter((LARGE_INTEGER *)p_vTarget);
        break;
    case 2:
        TMR_PC_fn_vReadTSC((unsigned __int64 *)p_vTarget);
        break;
    }

}

unsigned long __cdecl TMR_PC_fn_bHasCPUID(void)
{
    unsigned long ulResult;

    __asm {
        pushfd
        pop  eax
        test eax, 0x200000
        jz   try_set

        and  eax, 0xffdfffff
        push eax
        popfd
        pushfd
        pop  eax
        test eax, 0x200000
        jz   supported
        jmp  not_supported
    try_set:
        or   eax, 0x200000
        push eax
        popfd
        pushfd
        pop  eax
        test eax, 0x200000
        jnz  supported
        jmp  not_supported
    supported:
        mov  eax, 1
        jmp  done
    not_supported:
        mov  eax, 0
    done:
        mov  ulResult, eax
    }

    return ulResult;
}

unsigned long __cdecl TMR_PC_fn_ulGetCPUSignature(void)
{
    unsigned long ulSig;

    __asm {
        mov   eax, 1
        _emit 0x0f
        _emit 0xa2
        mov   ulSig, eax
    }
    return ulSig;
}

unsigned long __cdecl TMR_PC_fn_ulReadCpuVendorString(void)
{

    __asm {
        mov   eax, 0
        _emit 0x0f
        _emit 0xa2
        mov   word ptr [TMR_PC_g_aucCpuVendor + 0], bx
        shr   ebx, 16
        mov   word ptr [TMR_PC_g_aucCpuVendor + 2], bx
        mov   word ptr [TMR_PC_g_aucCpuVendor + 4], dx
        shr   edx, 16
        mov   word ptr [TMR_PC_g_aucCpuVendor + 6], dx
        mov   word ptr [TMR_PC_g_aucCpuVendor + 8], cx
        shr   ecx, 16
        mov   word ptr [TMR_PC_g_aucCpuVendor + 10], cx
    }
}

int __cdecl TMR_PC_fn_bIsTscUsableForVendor(void)
{
    int bResult = 0;

    if (TMR_PC_fn_bHasCPUID())
    {
        TMR_PC_g_ulCpuSignature = TMR_PC_fn_ulGetCPUSignature();
        TMR_PC_fn_ulReadCpuVendorString();

        if (strcmp((const char *)TMR_PC_g_aucCpuVendor, "GenuineIntel") == 0)
        {
            switch ((TMR_PC_g_ulCpuSignature >> 8) & 0xf)
            {
            case 4:
                break;
            case 5:
                bResult = 1;
                break;
            case 6:
                bResult = 1;
                break;
            }
        }
        else if (strcmp((const char *)TMR_PC_g_aucCpuVendor, "AuthenticAMD") == 0)
        {
            switch (TMR_PC_g_ulCpuSignature & 0xff0)
            {
            case 0x500:
            case 0x510:
                break;
            case 0x520:
            case 0x530:
            case 0x560:
            case 0x570:
            case 0x580:
            case 0x590:
                bResult = 1;
                break;
            }
        }
        else if (strcmp((const char *)TMR_PC_g_aucCpuVendor, "CyrixInstead") == 0)
        {
            switch ((TMR_PC_g_ulCpuSignature >> 8) & 0xf)
            {
            case 4:
                break;
            case 5:
                break;
            case 6:
                bResult = 1;
                break;
            }
        }
    }
    return bResult;
}
