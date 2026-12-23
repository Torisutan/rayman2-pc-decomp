#include "GliDX6vf/GliDX6vf.h"
#include "GliDX6vf/GliDX6vf_State.h"

#include <math.h>

#define GLI_DDCAPS_3D 0x00000001u
#define GLI_DDCAPS_PALETTE 0x00008000u
#define GLI_DDCAPS2_NONLOCALVIDMEM 0x00000200u
#define GLI_DDCAPS2_CANRENDERWINDOWED 0x00080000u
#define GLI_DDPCAPS_8BIT 0x00000004u
#define GLI_DDPCAPS_ALLOW256 0x00000040u
#define GLI_DDSCAPS_MIPMAP 0x00400000u
#define GLI_DDWAITVB_BLOCKBEGIN 0x00000001u

#define GLI_TIMER_HIGH_FREQUENCY 1
#define GLI_REFRESH_SAMPLE_COUNT 70
#define GLI_REFRESH_DROPPED_COUNT 5
#define GLI_REFRESH_SUM_COUNT 60

#define M_ulDeviceCaps(caps)  (((DWORD *)(caps))[1])
#define M_ulTextureCaps(caps) (((DWORD *)(caps))[2])
#define M_fRefreshRate(caps)  (((float *)(caps))[10])

HRESULT __cdecl GLI_ReadDirectDrawCaps(void *gliCaps, DWORD capsSelector, void *directDraw4)
{
    GLI_IDirectDraw4 *ddraw = (GLI_IDirectDraw4 *)directDraw4;
    GLI_DDCAPS_DX6 halCaps;
    GLI_DDCAPS_DX6 helCaps;
    GLI_DDCAPS_DX6 *selectedCaps;
    HRESULT result;

    memset(&halCaps, 0, sizeof(halCaps));
    memset(&helCaps, 0, sizeof(helCaps));
    halCaps.dwSize = helCaps.dwSize = sizeof(GLI_DDCAPS_DX6);

    result = ddraw->lpVtbl->GetCaps(ddraw, &halCaps, &helCaps);
    if (result != 0) {
        char message[0x200];

        FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM, NULL, result, 0, message, sizeof(message), NULL);
        return result;
    }

    selectedCaps = (capsSelector & 1) ? &halCaps : &helCaps;

    if (selectedCaps->dwCaps & GLI_DDCAPS_3D)
        M_ulDeviceCaps(gliCaps) |= 0x1;
    if ((selectedCaps->dwCaps & GLI_DDCAPS_PALETTE) &&
        (selectedCaps->dwPalCaps & GLI_DDPCAPS_8BIT) && (selectedCaps->dwPalCaps & GLI_DDPCAPS_ALLOW256))
        M_ulTextureCaps(gliCaps) |= 0x1;
    if (selectedCaps->dwCaps2 & GLI_DDCAPS2_NONLOCALVIDMEM)
        M_ulDeviceCaps(gliCaps) |= 0x2;
    if (selectedCaps->dwCaps2 & GLI_DDCAPS2_CANRENDERWINDOWED)
        M_ulDeviceCaps(gliCaps) |= 0x28;
    if (selectedCaps->ddsCaps[0] & GLI_DDSCAPS_MIPMAP)
        M_ulTextureCaps(gliCaps) |= 0x4;

    if (GLI_g_TimerGetCounter != NULL && GLI_g_TimerTickPerSecond != NULL)
    {
        unsigned int  samples[GLI_REFRESH_SAMPLE_COUNT];
        LARGE_INTEGER previousCounter, currentCounter;
        unsigned int  i;
        DWORD         sum;

        result = ddraw->lpVtbl->WaitForVerticalBlank(ddraw, GLI_DDWAITVB_BLOCKBEGIN, NULL);
        if (result < 0)
            M_fRefreshRate(gliCaps) = 0.0f;
        else
        {
            ((GLI_TimerGetCounterFunction)GLI_g_TimerGetCounter)(GLI_TIMER_HIGH_FREQUENCY, &previousCounter);
            for (i = 0; i < GLI_REFRESH_SAMPLE_COUNT; i++)
            {
                result = ddraw->lpVtbl->WaitForVerticalBlank(ddraw, GLI_DDWAITVB_BLOCKBEGIN, NULL);
                if (result < 0)
                    break;
                ((GLI_TimerGetCounterFunction)GLI_g_TimerGetCounter)(GLI_TIMER_HIGH_FREQUENCY, &currentCounter);
                samples[i] = currentCounter.LowPart - previousCounter.LowPart;
                previousCounter = currentCounter;
            }

            if (i < GLI_REFRESH_SAMPLE_COUNT)
                M_fRefreshRate(gliCaps) = 0.0f;
            else
            {
                GLI_vSortValuesAscending(samples, GLI_REFRESH_SAMPLE_COUNT);
                sum = 0;
                for (i = 0; i < GLI_REFRESH_SUM_COUNT; i++)
                    sum += samples[GLI_REFRESH_DROPPED_COUNT + i];

                M_fRefreshRate(gliCaps) = (float)floor(0.5 - (-60.0 / ((double)sum /
                    (double)((GLI_TimerTickPerSecondFunction)GLI_g_TimerTickPerSecond)(GLI_TIMER_HIGH_FREQUENCY))));
            }
        }
    }
    else
        M_fRefreshRate(gliCaps) = 60.0f;

    return result;
}
