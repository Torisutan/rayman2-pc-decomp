#include <math.h>
#include <stddef.h>
#include "IPT/IPT.h"
#include "IPT/IPT_KDef.h"
#include "INO/INO.h"

#define IPT_PC_M_pKbState(hDev)       ((INO_tdstKeyboardState *)(hDev)->m_p_stState)
#define IPT_PC_M_wKbTab(hDev)         ((short)IPT_PC_M_pKbState(hDev)->wCurrentTab)
#define IPT_PC_M_ucKbKey(hDev, wTab)  \
    (IPT_PC_M_pKbState(hDev)->a_ucTabKey[wTab][IPT_g_hNextParameter->u_ElementUnion.swKey])
#define IPT_PC_M_ucKbKeyNow(hDev)     IPT_PC_M_ucKbKey(hDev, IPT_PC_M_wKbTab(hDev))
#define IPT_PC_M_ucKbKeyBefore(hDev)  IPT_PC_M_ucKbKey(hDev, 1 - IPT_PC_M_wKbTab(hDev))

#define IPT_PC_pfnPadReadDirs(pDev, n) \
    INO_PC_uwGetHistoricRecordSecondWord((pDev), (short)(n))

#define IPT_PC_pfnPadReadButtons(pDev, n) \
    INO_PC_ulGetHistoricRecordFirstDword((pDev), (short)(n))

#define IPT_PC_M_swAction()             (IPT_g_hNextParameter->u_ElementUnion.swPadAction)
#define IPT_PC_M_ulButtonFlag()         (IPT_g_ulPadAndJoyButtonFlag[IPT_PC_M_swAction() - IPT_E_PadFirstButton])
#define IPT_PC_M_bButtonOn(ulButtons)   (((ulButtons) & IPT_PC_M_ulButtonFlag()) == IPT_PC_M_ulButtonFlag())
#define IPT_PC_M_bButtonOff(ulButtons)  (((ulButtons) & IPT_PC_M_ulButtonFlag()) != IPT_PC_M_ulButtonFlag())
#define IPT_PC_M_bIsButtonAction()      \
    (IPT_PC_M_swAction() >= IPT_E_PadFirstButton && IPT_PC_M_swAction() <= IPT_E_PadLastButton)
#define IPT_PC_M_ucPadCounter(ulPad)    \
    (IPT_g_hInputStructure.p_ucPadAndJoyCounter[ulPad][IPT_PC_M_swAction()])
#define IPT_PC_M_bPadCounterInRange(ulPad)                                   \
    (IPT_PC_M_ucPadCounter(ulPad) >= IPT_g_hNextParameter->ucMinCounterInput  \
     && IPT_PC_M_ucPadCounter(ulPad) <= IPT_g_hNextParameter->ucMaxCounterInput)

#define IPT_PC_M_uwPadDirs(pState)      ((pState)->uwDirection)
#define IPT_PC_M_ulPadButtons(pState)   ((pState)->ulButtons)

#define IPT_KW_xJoyAxisScale  (100.0f)

#define IPT_PC_M_lJoyPos(hDev, n)    (((INO_PC_tdstJoyState *)(hDev)->m_p_stState)->a_lAxis[n])
#define IPT_PC_M_lJoyRange(hDev, n)  (((INO_PC_tdstAxisDeviceCaps *)(hDev)->m_p_stCaps)->a_stAxis[n].m_lRange)

#define IPT_M_JoyOrPadActive(n) \
    (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+(n)] == IPT_C_JoyKeywordDeviceActive || \
     IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+(n)] == IPT_C_ActivatePadDevice)

#define IPT_PC_M_ulJoyButtonFlag()        (IPT_g_ulPadAndJoyButtonFlag[IPT_g_hNextParameter->u_ElementUnion.swPadAction - IPT_E_JoyFirstButton])
#define IPT_PC_M_bJoyButtonOn(ulButtons)  (((ulButtons) & IPT_PC_M_ulJoyButtonFlag()) == IPT_PC_M_ulJoyButtonFlag())
#define IPT_PC_M_bJoyButtonOff(ulButtons) (((ulButtons) & IPT_PC_M_ulJoyButtonFlag()) != IPT_PC_M_ulJoyButtonFlag())
#define IPT_PC_M_bIsJoyButtonAction()     \
    (IPT_g_hNextParameter->u_ElementUnion.swJoyAction >= IPT_E_JoyFirstButton \
     && IPT_g_hNextParameter->u_ElementUnion.swJoyAction <= IPT_E_JoyLastButton)

#define IPT_PC_M_uwDevDirs(hDev)     IPT_PC_M_uwPadDirs((INO_PC_tdstJoyState *)(hDev)->m_p_stState)
#define IPT_PC_M_ulDevButtons(hDev)  IPT_PC_M_ulPadButtons((INO_PC_tdstJoyState *)(hDev)->m_p_stState)

/* 0x0045FEB0 */
extern long __cdecl _ftol(void);

/* 0x004A0FE0 */
const unsigned long IPT_KW_aulCorrectionTable[46] = {
    0x3F800000, 0x3F800818, 0x3F802058, 0x3F8048BF, 0x3F808134, 0x3F80C9A7,
    0x3F8121FF, 0x3F818A11, 0x3F8201CD, 0x3F8288F0, 0x3F831F58, 0x3F83C4CA,
    0x3F847914, 0x3F853BF3, 0x3F860D2C, 0x3F86EC85, 0x3F87D9A1, 0x3F88D44E,
    0x3F89DC38, 0x3F8AF113, 0x3F8C129D, 0x3F8D4079, 0x3F8E7A5B, 0x3F8FC001,
    0x3F91110E, 0x3F926D40, 0x3F93D439, 0x3F9545B7, 0x3F96C16E, 0x3F984702,
    0x3F99D639, 0x3F9B6EC6, 0x3F9D1056, 0x3F9EBAAE, 0x3FA06D7A, 0x3FA22889,
    0x3FA3EB85, 0x3FA5B635, 0x3FA7885D, 0x3FA961C3, 0x3FAB421C, 0x3FAD293D,
    0x3FAF16E3, 0x3FB10ADD, 0x3FB304EE, 0x3FB504F7
};

#define IPT_C_KeyWordElementSize 8

enum { IPT_C_lAxisCapsRangeOffset = offsetof(INO_PC_tdstAxisDeviceCaps, a_stAxis)
                                  + offsetof(INO_tdstAxisCaps, m_lRange) };

/* 0x0042EAF0 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_And(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = ((IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE)
              & (IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE))
             ? IPT_C_TRUE : IPT_C_FALSE;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_Or(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = ((IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE)
              | (IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE))
             ? IPT_C_TRUE : IPT_C_FALSE;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_Not(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = (IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_FALSE) ? IPT_C_TRUE : IPT_C_FALSE;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_KeyJustPressed(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    INO_tdstDevice *hDev = (INO_tdstDevice *)IPT_g_hInputStructure.a_hINODevice[IPT_E_KeyboardDeviceEvent];
    unsigned char   ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    if (IPT_PC_M_ucKbKeyNow(hDev) && !IPT_PC_M_ucKbKeyBefore(hDev))
        ucReturn = IPT_C_TRUE;
    else
        ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter++;
    IPT_g_ulAnyDeviceInputFlag |= ucReturn;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_KeyJustReleased(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    INO_tdstDevice *hDev = (INO_tdstDevice *)IPT_g_hInputStructure.a_hINODevice[IPT_E_KeyboardDeviceEvent];
    unsigned char   ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    if (!IPT_PC_M_ucKbKeyNow(hDev) && IPT_PC_M_ucKbKeyBefore(hDev))
        ucReturn = IPT_C_TRUE;
    else
        ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_KeyPressed(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    INO_tdstDevice *hDev = (INO_tdstDevice *)IPT_g_hInputStructure.a_hINODevice[IPT_E_KeyboardDeviceEvent];
    unsigned char   ucReturn;
    unsigned char   ucCounter;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    if (IPT_PC_M_ucKbKeyNow(hDev)
        && (ucCounter = IPT_g_hInputStructure.p_ucKeyboardCounter[IPT_g_hNextParameter->u_ElementUnion.swKey])
           >= IPT_g_hNextParameter->ucMinCounterInput
        && ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
        ucReturn = IPT_C_TRUE;
    else
        ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter++;
    IPT_g_ulAnyDeviceInputFlag |= ucReturn;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_KeyReleased(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    INO_tdstDevice *hDev = (INO_tdstDevice *)IPT_g_hInputStructure.a_hINODevice[IPT_E_KeyboardDeviceEvent];
    unsigned char   ucReturn;
    unsigned char   ucCounter;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    if (!IPT_PC_M_ucKbKeyNow(hDev)
        && (ucCounter = IPT_g_hInputStructure.p_ucKeyboardCounter[IPT_g_hNextParameter->u_ElementUnion.swKey])
           >= IPT_g_hNextParameter->ucMinCounterInput
        && ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
        ucReturn = IPT_C_TRUE;
    else
        ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_PadJustPressed(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    INO_tdstDevice *hDev;
    INO_PC_tdstJoyState *pState;
    unsigned short uwDirs;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulPadNumber];
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+ulPadNumber] == IPT_C_ActivatePadDevice)
    {
        pState = (INO_PC_tdstJoyState *)hDev->m_p_stState;
        uwDirs = ~IPT_PC_pfnPadReadDirs(hDev, 1) & IPT_PC_M_uwPadDirs(pState);
        switch (IPT_PC_M_swAction())
        {
            case IPT_E_PadUp:    ucReturn = (uwDirs >> 2) & 1; break;
            case IPT_E_PadDown:  ucReturn = (uwDirs >> 3) & 1; break;
            case IPT_E_PadLeft:  ucReturn = uwDirs & 1; break;
            case IPT_E_PadRight: ucReturn = (uwDirs >> 1) & 1; break;
            default:
                if (IPT_PC_M_bIsButtonAction())
                    ucReturn = (IPT_PC_M_bButtonOn(IPT_PC_M_ulPadButtons(pState))
                                && IPT_PC_M_bButtonOff(IPT_PC_pfnPadReadButtons(hDev, 1)))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    IPT_g_ulAnyDeviceInputFlag |= ucReturn;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_PadJustReleased(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    INO_tdstDevice *hDev;
    INO_PC_tdstJoyState *pState;
    unsigned short uwDirs;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulPadNumber];
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+ulPadNumber] == IPT_C_ActivatePadDevice)
    {
        pState = (INO_PC_tdstJoyState *)hDev->m_p_stState;
        uwDirs = IPT_PC_pfnPadReadDirs(hDev, 1) & ~IPT_PC_M_uwPadDirs(pState);
        switch (IPT_PC_M_swAction())
        {
            case IPT_E_PadUp:    ucReturn = (uwDirs >> 2) & 1; break;
            case IPT_E_PadDown:  ucReturn = (uwDirs >> 3) & 1; break;
            case IPT_E_PadLeft:  ucReturn = uwDirs & 1; break;
            case IPT_E_PadRight: ucReturn = (uwDirs >> 1) & 1; break;
            default:
                if (IPT_PC_M_bIsButtonAction())
                    ucReturn = (IPT_PC_M_bButtonOff(IPT_PC_M_ulPadButtons(pState))
                                && IPT_PC_M_bButtonOn(IPT_PC_pfnPadReadButtons(hDev, 1)))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_PadPressed(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    INO_tdstDevice *hDev;
    INO_PC_tdstJoyState *pState;
    unsigned short uwDirs;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulPadNumber];
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+ulPadNumber] == IPT_C_ActivatePadDevice)
    {
        pState = (INO_PC_tdstJoyState *)hDev->m_p_stState;
        uwDirs = IPT_PC_M_uwPadDirs(pState);
        switch (IPT_g_hNextParameter->u_ElementUnion.swPadAction)
        {
            case IPT_E_PadUp:
                ucReturn = ((uwDirs & 4)
                  &&(IPT_g_hInputStructure.p_ucPadAndJoyCounter[ulPadNumber][IPT_g_hNextParameter->u_ElementUnion.swPadAction]>=IPT_g_hNextParameter->ucMinCounterInput)
                  &&(IPT_g_hInputStructure.p_ucPadAndJoyCounter[ulPadNumber][IPT_g_hNextParameter->u_ElementUnion.swPadAction]<=IPT_g_hNextParameter->ucMaxCounterInput)
                 )?IPT_C_TRUE:IPT_C_FALSE;
                break;
            case IPT_E_PadDown:
                ucReturn = ((uwDirs & 8)
                  &&(IPT_g_hInputStructure.p_ucPadAndJoyCounter[ulPadNumber][IPT_g_hNextParameter->u_ElementUnion.swPadAction]>=IPT_g_hNextParameter->ucMinCounterInput)
                  &&(IPT_g_hInputStructure.p_ucPadAndJoyCounter[ulPadNumber][IPT_g_hNextParameter->u_ElementUnion.swPadAction]<=IPT_g_hNextParameter->ucMaxCounterInput)
                 )?IPT_C_TRUE:IPT_C_FALSE;
                break;
            case IPT_E_PadLeft:
                ucReturn = ((uwDirs & 1)
                  &&(IPT_g_hInputStructure.p_ucPadAndJoyCounter[ulPadNumber][IPT_g_hNextParameter->u_ElementUnion.swPadAction]>=IPT_g_hNextParameter->ucMinCounterInput)
                  &&(IPT_g_hInputStructure.p_ucPadAndJoyCounter[ulPadNumber][IPT_g_hNextParameter->u_ElementUnion.swPadAction]<=IPT_g_hNextParameter->ucMaxCounterInput)
                 )?IPT_C_TRUE:IPT_C_FALSE;
                break;
            case IPT_E_PadRight:
                ucReturn = ((uwDirs & 2)
                  &&(IPT_g_hInputStructure.p_ucPadAndJoyCounter[ulPadNumber][IPT_g_hNextParameter->u_ElementUnion.swPadAction]>=IPT_g_hNextParameter->ucMinCounterInput)
                  &&(IPT_g_hInputStructure.p_ucPadAndJoyCounter[ulPadNumber][IPT_g_hNextParameter->u_ElementUnion.swPadAction]<=IPT_g_hNextParameter->ucMaxCounterInput)
                 )?IPT_C_TRUE:IPT_C_FALSE;
                break;
            default:
                if (IPT_g_hNextParameter->u_ElementUnion.swPadAction>=IPT_E_PadFirstButton&&IPT_g_hNextParameter->u_ElementUnion.swPadAction<=IPT_E_PadLastButton)
                    ucReturn = (IPT_PC_M_bButtonOn(IPT_PC_M_ulPadButtons(pState))
                                &&(IPT_g_hInputStructure.p_ucPadAndJoyCounter[ulPadNumber][IPT_g_hNextParameter->u_ElementUnion.swPadAction]>=IPT_g_hNextParameter->ucMinCounterInput)
                                &&(IPT_g_hInputStructure.p_ucPadAndJoyCounter[ulPadNumber][IPT_g_hNextParameter->u_ElementUnion.swPadAction]<=IPT_g_hNextParameter->ucMaxCounterInput))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    IPT_g_ulAnyDeviceInputFlag |= ucReturn;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_PadReleased(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    INO_tdstDevice *hDev;
    INO_PC_tdstJoyState *pState;
    unsigned short uwDirs;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulPadNumber];
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+ulPadNumber] == IPT_C_ActivatePadDevice)
    {
        pState = (INO_PC_tdstJoyState *)hDev->m_p_stState;
        uwDirs = ~IPT_PC_M_uwPadDirs(pState);
        switch (IPT_PC_M_swAction())
        {
            case IPT_E_PadUp:
                ucReturn = ((uwDirs & 4) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadDown:
                ucReturn = ((uwDirs & 8) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadLeft:
                ucReturn = ((uwDirs & 1) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadRight:
                ucReturn = ((uwDirs & 2) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            default:
                if (IPT_PC_M_bIsButtonAction())
                    ucReturn = (IPT_PC_M_bButtonOff(IPT_PC_M_ulPadButtons(pState))
                                && IPT_PC_M_bPadCounterInRange(ulPadNumber))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickAxeValue(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulJoyNumber;
    unsigned long  ulActionNumber;
    long           lMinValue, lMaxValue;
    float          dfPosition, dfTest;
    INO_tdstDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    IPT_g_hNextParameter++;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulJoyNumber];
    ulActionNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;
    IPT_g_hNextParameter++;
    lMinValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMin;
    IPT_g_hNextParameter++;
    lMaxValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMax;

    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber] == IPT_C_ActivateJoystickDevice)
    {
        switch (ulActionNumber)
        {
            case IPT_E_JoyXValue: dfPosition = (float)IPT_PC_M_lJoyPos(hDev, 0) / IPT_PC_M_lJoyRange(hDev, 0); break;
            case IPT_E_JoyYValue: dfPosition = (float)IPT_PC_M_lJoyPos(hDev, 1) / IPT_PC_M_lJoyRange(hDev, 1); break;
            case IPT_E_JoyZValue: dfPosition = (float)IPT_PC_M_lJoyPos(hDev, 2) / IPT_PC_M_lJoyRange(hDev, 2); break;
            case IPT_E_JoyRValue: dfPosition = (float)IPT_PC_M_lJoyPos(hDev, 3) / IPT_PC_M_lJoyRange(hDev, 3); break;
            case IPT_E_JoyUValue: dfPosition = (float)IPT_PC_M_lJoyPos(hDev, 4) / IPT_PC_M_lJoyRange(hDev, 4); break;
            case IPT_E_JoyVValue: dfPosition = (float)IPT_PC_M_lJoyPos(hDev, 5) / IPT_PC_M_lJoyRange(hDev, 5); break;
        }

        dfTest = dfPosition * IPT_KW_xJoyAxisScale;
        ucReturn = ((long)dfTest >= lMinValue && (long)dfTest <= lMaxValue) ? IPT_C_TRUE : IPT_C_FALSE;
        if (ucReturn == IPT_C_TRUE)
            IPT_g_h_ActualEntryInput->xAnalogicValue = dfTest;
    }

    IPT_g_hNextParameter++;
    return (ucReturn);
}

/* 0x0042F390 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickAngularValue(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char   ucReturn = IPT_C_FALSE;
    unsigned long   ulJoyNumber;
    unsigned long   ulActionNumberX;
    unsigned long   ulActionNumberY;
    long            lMinValue, lMaxValue;
    float           fAxisA;
    float           fAxisB;
    float           fAngle;
    long            lAngle;
    INO_tdstDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    IPT_g_hNextParameter++;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulJoyNumber];
    ulActionNumberX = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;
    IPT_g_hNextParameter++;
    ulActionNumberY = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;
    IPT_g_hNextParameter++;
    lMinValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMin;
    IPT_g_hNextParameter++;
    lMaxValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMax;
    IPT_g_hNextParameter++;

    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber] == IPT_C_ActivateJoystickDevice)
    {
        switch (ulActionNumberX)
        {
            case IPT_E_JoyXValue: fAxisA = (float)IPT_PC_M_lJoyPos(hDev, 0) / IPT_PC_M_lJoyRange(hDev, 0); break;
            case IPT_E_JoyYValue: fAxisA = (float)IPT_PC_M_lJoyPos(hDev, 1) / IPT_PC_M_lJoyRange(hDev, 1); break;
            case IPT_E_JoyZValue: fAxisA = (float)IPT_PC_M_lJoyPos(hDev, 2) / IPT_PC_M_lJoyRange(hDev, 2); break;
            case IPT_E_JoyRValue: fAxisA = (float)IPT_PC_M_lJoyPos(hDev, 3) / IPT_PC_M_lJoyRange(hDev, 3); break;
            case IPT_E_JoyUValue: fAxisA = (float)IPT_PC_M_lJoyPos(hDev, 4) / IPT_PC_M_lJoyRange(hDev, 4); break;
            case IPT_E_JoyVValue: fAxisA = (float)IPT_PC_M_lJoyPos(hDev, 5) / IPT_PC_M_lJoyRange(hDev, 5); break;
            default: fAxisA = (float)lMinValue; break;
        }
        switch (ulActionNumberY)
        {
            case IPT_E_JoyXValue: fAxisB = (float)IPT_PC_M_lJoyPos(hDev, 0) / IPT_PC_M_lJoyRange(hDev, 0); break;
            case IPT_E_JoyYValue: fAxisB = (float)IPT_PC_M_lJoyPos(hDev, 1) / IPT_PC_M_lJoyRange(hDev, 1); break;
            case IPT_E_JoyZValue: fAxisB = (float)IPT_PC_M_lJoyPos(hDev, 2) / IPT_PC_M_lJoyRange(hDev, 2); break;
            case IPT_E_JoyRValue: fAxisB = (float)IPT_PC_M_lJoyPos(hDev, 3) / IPT_PC_M_lJoyRange(hDev, 3); break;
            case IPT_E_JoyUValue: fAxisB = (float)IPT_PC_M_lJoyPos(hDev, 4) / IPT_PC_M_lJoyRange(hDev, 4); break;
            case IPT_E_JoyVValue: fAxisB = (float)IPT_PC_M_lJoyPos(hDev, 5) / IPT_PC_M_lJoyRange(hDev, 5); break;
            default: fAxisB = (float)lMinValue; break;
        }

        if (!((fAxisB > -0.001 && fAxisB < 0.001)
              && (fAxisA > -0.001 && fAxisA < 0.001)))
        {
            fAngle = atan2(fAxisB, fAxisA);
            fAngle *= MTH_C_180ByPi;
        }
        else
        {
            fAngle = MTH_C_ZERO;
        }

        lAngle = (long)fAngle;
        if (lAngle >= lMinValue && lAngle <= lMaxValue)
        {
            IPT_g_h_ActualEntryInput->xAnalogicValue = fAngle;
            ucReturn = IPT_C_TRUE;
        }
    }

    IPT_g_hNextParameter++;
    return ucReturn;
}

/* 0x0042F590 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickTrueNormValue(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char   ucReturn = IPT_C_FALSE;
    unsigned long   ulJoyNumber;
    unsigned long   ulActionNumberX;
    unsigned long   ulActionNumberY;
    long            lMinValue, lMaxValue;
    double          dAxisA;
    double          dAxisB;
    double          dNorm;
    long            lNorm;
    INO_tdstDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    IPT_g_hNextParameter++;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulJoyNumber];
    ulActionNumberX = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;
    IPT_g_hNextParameter++;
    ulActionNumberY = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;
    IPT_g_hNextParameter++;
    lMinValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMin;
    IPT_g_hNextParameter++;
    lMaxValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMax;
    IPT_g_hNextParameter++;

    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber] == IPT_C_ActivateJoystickDevice)
    {
        switch (ulActionNumberX)
        {
            case IPT_E_JoyXValue: dAxisA = (double)IPT_PC_M_lJoyPos(hDev, 0) / IPT_PC_M_lJoyRange(hDev, 0); break;
            case IPT_E_JoyYValue: dAxisA = (double)IPT_PC_M_lJoyPos(hDev, 1) / IPT_PC_M_lJoyRange(hDev, 1); break;
            case IPT_E_JoyZValue: dAxisA = (double)IPT_PC_M_lJoyPos(hDev, 2) / IPT_PC_M_lJoyRange(hDev, 2); break;
            case IPT_E_JoyRValue: dAxisA = (double)IPT_PC_M_lJoyPos(hDev, 3) / IPT_PC_M_lJoyRange(hDev, 3); break;
            case IPT_E_JoyUValue: dAxisA = (double)IPT_PC_M_lJoyPos(hDev, 4) / IPT_PC_M_lJoyRange(hDev, 4); break;
            case IPT_E_JoyVValue: dAxisA = (double)IPT_PC_M_lJoyPos(hDev, 5) / IPT_PC_M_lJoyRange(hDev, 5); break;
            default: dAxisA = (double)lMinValue; break;
        }
        switch (ulActionNumberY)
        {
            case IPT_E_JoyXValue: dAxisB = (double)IPT_PC_M_lJoyPos(hDev, 0) / IPT_PC_M_lJoyRange(hDev, 0); break;
            case IPT_E_JoyYValue: dAxisB = (double)IPT_PC_M_lJoyPos(hDev, 1) / IPT_PC_M_lJoyRange(hDev, 1); break;
            case IPT_E_JoyZValue: dAxisB = (double)IPT_PC_M_lJoyPos(hDev, 2) / IPT_PC_M_lJoyRange(hDev, 2); break;
            case IPT_E_JoyRValue: dAxisB = (double)IPT_PC_M_lJoyPos(hDev, 3) / IPT_PC_M_lJoyRange(hDev, 3); break;
            case IPT_E_JoyUValue: dAxisB = (double)IPT_PC_M_lJoyPos(hDev, 4) / IPT_PC_M_lJoyRange(hDev, 4); break;
            case IPT_E_JoyVValue: dAxisB = (double)IPT_PC_M_lJoyPos(hDev, 5) / IPT_PC_M_lJoyRange(hDev, 5); break;
            default: dAxisB = (double)lMinValue; break;
        }

        dNorm = sqrt(dAxisA * dAxisA + dAxisB * dAxisB) * 100.0;
        lNorm = (long)dNorm;
        if (lNorm >= lMinValue && lNorm <= lMaxValue)
        {
            IPT_g_h_ActualEntryInput->xAnalogicValue = (float)dNorm;
            ucReturn = IPT_C_TRUE;
        }
    }

    IPT_g_hNextParameter++;
    return ucReturn;
}

/* 0x0042F750 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickCorrectedNormValue(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char   ucReturn = IPT_C_FALSE;
    unsigned long   ulJoyNumber;
    unsigned long   ulActionNumberX;
    unsigned long   ulActionNumberY;
    long            lMinValue, lMaxValue;
    double          dAxisA;
    double          dAxisB;
    double          dAngle;
    double          dNorm;
    float           fAngleIdx;
    long            lIndex;
    float           fCorrection;
    float           fValue;
    long            lValue;
    INO_tdstDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    IPT_g_hNextParameter++;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulJoyNumber];
    ulActionNumberX = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;
    IPT_g_hNextParameter++;
    ulActionNumberY = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;
    IPT_g_hNextParameter++;
    lMinValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMin;
    IPT_g_hNextParameter++;
    lMaxValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMax;
    IPT_g_hNextParameter++;

    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber] == IPT_C_ActivateJoystickDevice)
    {

        switch (ulActionNumberX)
        {
            case IPT_E_JoyXValue: dAxisA = (double)IPT_PC_M_lJoyPos(hDev, 0) / IPT_PC_M_lJoyRange(hDev, 0); break;
            case IPT_E_JoyYValue: dAxisA = (double)IPT_PC_M_lJoyPos(hDev, 1) / IPT_PC_M_lJoyRange(hDev, 1); break;
            case IPT_E_JoyZValue: dAxisA = (double)IPT_PC_M_lJoyPos(hDev, 2) / IPT_PC_M_lJoyRange(hDev, 2); break;
            case IPT_E_JoyRValue: dAxisA = (double)IPT_PC_M_lJoyPos(hDev, 3) / IPT_PC_M_lJoyRange(hDev, 3); break;
            case IPT_E_JoyUValue: dAxisA = (double)IPT_PC_M_lJoyPos(hDev, 4) / IPT_PC_M_lJoyRange(hDev, 4); break;
            case IPT_E_JoyVValue: dAxisA = (double)IPT_PC_M_lJoyPos(hDev, 5) / IPT_PC_M_lJoyRange(hDev, 5); break;
            default: dAxisA = *(const float *)&_hKeyWordElement; break;
        }
        switch (ulActionNumberY)
        {
            case IPT_E_JoyXValue: dAxisB = (double)IPT_PC_M_lJoyPos(hDev, 0) / IPT_PC_M_lJoyRange(hDev, 0); break;
            case IPT_E_JoyYValue: dAxisB = (double)IPT_PC_M_lJoyPos(hDev, 1) / IPT_PC_M_lJoyRange(hDev, 1); break;
            case IPT_E_JoyZValue: dAxisB = (double)IPT_PC_M_lJoyPos(hDev, 2) / IPT_PC_M_lJoyRange(hDev, 2); break;
            case IPT_E_JoyRValue: dAxisB = (double)IPT_PC_M_lJoyPos(hDev, 3) / IPT_PC_M_lJoyRange(hDev, 3); break;
            case IPT_E_JoyUValue: dAxisB = (double)IPT_PC_M_lJoyPos(hDev, 4) / IPT_PC_M_lJoyRange(hDev, 4); break;
            case IPT_E_JoyVValue: dAxisB = (double)IPT_PC_M_lJoyPos(hDev, 5) / IPT_PC_M_lJoyRange(hDev, 5); break;
            default: dAxisB = *(const float *)&_hKeyWordElement; break;
        }

        dAngle = atan2(fabs(dAxisB), fabs(dAxisA));
        dNorm = sqrt(dAxisA * dAxisA + dAxisB * dAxisB) * 100.0;

        /* 0x49C6C0 */
        fAngleIdx = 7.853981633974482E-1 - fabs(dAngle - 7.853981633974482E-1);
        lIndex = (long)(fAngleIdx * -MTH_C_180ByPi);
        fCorrection = *((const float *)IPT_KW_aulCorrectionTable - lIndex);
        fValue = (float)(dNorm / (double)fCorrection);

        if (!(fValue > MTH_C_ZERO))
        {
            fValue = MTH_C_ZERO;
        }
        else if (fValue > 100.0f)
        {
            fValue = 100.0f;
        }

        lValue = (long)fValue;
        if (lValue >= lMinValue && lValue <= lMaxValue)
        {
            IPT_g_h_ActualEntryInput->xAnalogicValue = fValue;
            ucReturn = IPT_C_TRUE;
        }
    }

    IPT_g_hNextParameter++;
    return ucReturn;
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickJustPressed(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulJoyNumber;
    INO_tdstDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulJoyNumber];
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber] == IPT_C_ActivateJoystickDevice)
    {
        if (IPT_PC_M_bIsJoyButtonAction())
            ucReturn = (IPT_PC_M_bJoyButtonOn(IPT_PC_M_ulPadButtons((INO_PC_tdstJoyState *)hDev->m_p_stState))
                        && IPT_PC_M_bJoyButtonOff(IPT_PC_pfnPadReadButtons(hDev, 1)))
                       ? IPT_C_TRUE : IPT_C_FALSE;
    }
    IPT_g_hNextParameter++;
    IPT_g_ulAnyDeviceInputFlag |= ucReturn;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickJustReleased(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulJoyNumber;
    INO_tdstDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulJoyNumber];
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber] == IPT_C_ActivateJoystickDevice)
    {
        if (IPT_PC_M_bIsJoyButtonAction())
            ucReturn = (IPT_PC_M_bJoyButtonOff(IPT_PC_M_ulPadButtons((INO_PC_tdstJoyState *)hDev->m_p_stState))
                        && IPT_PC_M_bJoyButtonOn(IPT_PC_pfnPadReadButtons(hDev, 1)))
                       ? IPT_C_TRUE : IPT_C_FALSE;
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickPressed(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulJoyNumber;
    INO_tdstDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulJoyNumber];
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber] == IPT_C_ActivateJoystickDevice)
    {
        if (IPT_PC_M_bIsJoyButtonAction())
            ucReturn = (IPT_PC_M_bJoyButtonOn(IPT_PC_M_ulPadButtons((INO_PC_tdstJoyState *)hDev->m_p_stState))
                        && IPT_PC_M_bPadCounterInRange(ulJoyNumber))
                       ? IPT_C_TRUE : IPT_C_FALSE;
    }
    IPT_g_hNextParameter++;
    IPT_g_ulAnyDeviceInputFlag |= ucReturn;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickReleased(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulJoyNumber;
    INO_tdstDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulJoyNumber = IPT_g_hNextParameter->u_ElementUnion.swJoyNumber;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulJoyNumber];
    IPT_g_hNextParameter++;
    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+ulJoyNumber] == IPT_C_ActivateJoystickDevice)
    {
        if (IPT_PC_M_bIsJoyButtonAction())
            ucReturn = (IPT_PC_M_bJoyButtonOff(IPT_PC_M_ulPadButtons((INO_PC_tdstJoyState *)hDev->m_p_stState))
                        && IPT_PC_M_bPadCounterInRange(ulJoyNumber))
                       ? IPT_C_TRUE : IPT_C_FALSE;
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickOrPadJustPressed(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    INO_tdstDevice *hDev;
    INO_PC_tdstJoyState *pState;
    unsigned short uwDirs;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulPadNumber];
    IPT_g_hNextParameter++;
    if (IPT_M_JoyOrPadActive(ulPadNumber))
    {
        pState = (INO_PC_tdstJoyState *)hDev->m_p_stState;
        uwDirs = ~IPT_PC_pfnPadReadDirs(hDev, 1) & IPT_PC_M_uwPadDirs(pState);
        switch (IPT_PC_M_swAction())
        {
            case IPT_E_PadUp:    ucReturn = (uwDirs >> 2) & 1; break;
            case IPT_E_PadDown:  ucReturn = (uwDirs >> 3) & 1; break;
            case IPT_E_PadLeft:  ucReturn = uwDirs & 1; break;
            case IPT_E_PadRight: ucReturn = (uwDirs >> 1) & 1; break;
            default:
                if (IPT_PC_M_bIsButtonAction())
                    ucReturn = (IPT_PC_M_bButtonOn(IPT_PC_M_ulPadButtons(pState))
                                && IPT_PC_M_bButtonOff(IPT_PC_pfnPadReadButtons(hDev, 1)))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    IPT_g_ulAnyDeviceInputFlag |= ucReturn;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickOrPadJustReleased(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    INO_tdstDevice *hDev;
    INO_PC_tdstJoyState *pState;
    unsigned short uwDirs;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulPadNumber];
    IPT_g_hNextParameter++;
    if (  IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+ulPadNumber]==IPT_C_ActivateJoystickDevice
        ||IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_Pad00DeviceEvent+ulPadNumber]==IPT_C_ActivatePadDevice)
    {
        pState = (INO_PC_tdstJoyState *)hDev->m_p_stState;
        uwDirs = IPT_PC_pfnPadReadDirs(hDev, 1) & ~IPT_PC_M_uwPadDirs(pState);
        switch (IPT_g_hNextParameter->u_ElementUnion.swPadAction)
        {
            case IPT_E_PadUp:    ucReturn = (uwDirs >> 2) & 1; break;
            case IPT_E_PadDown:  ucReturn = (uwDirs >> 3) & 1; break;
            case IPT_E_PadLeft:  ucReturn = uwDirs & 1; break;
            case IPT_E_PadRight: ucReturn = (uwDirs >> 1) & 1; break;
            default:
                if (IPT_PC_M_bIsButtonAction())
                    ucReturn = (IPT_PC_M_bButtonOff(IPT_PC_M_ulPadButtons(pState))
                                && IPT_PC_M_bButtonOn(IPT_PC_pfnPadReadButtons(hDev, 1)))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickOrPadPressed(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    INO_tdstDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulPadNumber];
    IPT_g_hNextParameter++;
    if (IPT_M_JoyOrPadActive(ulPadNumber))
    {
        switch (IPT_PC_M_swAction())
        {
            case IPT_E_PadUp:
                ucReturn = ((IPT_PC_M_uwDevDirs(hDev) & 4) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadDown:
                ucReturn = ((IPT_PC_M_uwDevDirs(hDev) & 8) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadLeft:
                ucReturn = ((IPT_PC_M_uwDevDirs(hDev) & 1) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadRight:
                ucReturn = ((IPT_PC_M_uwDevDirs(hDev) & 2) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            default:
                if (IPT_PC_M_bIsButtonAction())
                    ucReturn = (IPT_PC_M_bButtonOn(IPT_PC_M_ulDevButtons(hDev))
                                && IPT_PC_M_bPadCounterInRange(ulPadNumber))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    IPT_g_ulAnyDeviceInputFlag |= ucReturn;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_JoystickOrPadReleased(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char  ucReturn = IPT_C_FALSE;
    unsigned long  ulPadNumber;
    INO_tdstDevice *hDev;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_Pad00DeviceEvent+ulPadNumber];
    IPT_g_hNextParameter++;
    if (IPT_M_JoyOrPadActive(ulPadNumber))
    {
        switch (IPT_PC_M_swAction())
        {
            case IPT_E_PadUp:
                ucReturn = (!(IPT_PC_M_uwDevDirs(hDev) & 4) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadDown:
                ucReturn = (!(IPT_PC_M_uwDevDirs(hDev) & 8) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadLeft:
                ucReturn = (!(IPT_PC_M_uwDevDirs(hDev) & 1) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            case IPT_E_PadRight:
                ucReturn = (!(IPT_PC_M_uwDevDirs(hDev) & 2) && IPT_PC_M_bPadCounterInRange(ulPadNumber)) ? IPT_C_TRUE : IPT_C_FALSE;
                break;
            default:
                if (IPT_PC_M_bIsButtonAction())
                    ucReturn = (IPT_PC_M_bButtonOff(IPT_PC_M_ulDevButtons(hDev))
                                && IPT_PC_M_bPadCounterInRange(ulPadNumber))
                               ? IPT_C_TRUE : IPT_C_FALSE;
        }
    }
    IPT_g_hNextParameter++;
    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_ActionJustValidated(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = (IPT_fn_bIsJustValidated(
                    IPT_g_hNextParameter->u_ElementUnion.hEntryElement)
                == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE;
    IPT_g_hNextParameter++;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_ActionValidated(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = (IPT_fn_bIsValidated(
                    IPT_g_hNextParameter->u_ElementUnion.hEntryElement)
                == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE;
    IPT_g_hNextParameter++;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_ActionJustInvalidated(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = (IPT_fn_bIsJustInvalidated(
                    IPT_g_hNextParameter->u_ElementUnion.hEntryElement)
                == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE;
    IPT_g_hNextParameter++;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_ActionInvalidated(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ucReturn = (IPT_fn_bIsInvalidated(
                    IPT_g_hNextParameter->u_ElementUnion.hEntryElement)
                == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE;
    IPT_g_hNextParameter++;

    return (ucReturn);
}

/* 0x4301F0 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_Sequence(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_TRUE;
    unsigned long i;

    IPT_g_ulSequenceAnalyseNumber = 0;
    IPT_g_hNextParameter = _hKeyWordElement + 2;
    for (i = 0; ucReturn && i < _hKeyWordElement[1].u_ElementUnion.ulNumberOfSequence; i++)
        ucReturn = (unsigned char)(ucReturn &
                   ((IPT_fn_bIsKeyWordValid(IPT_g_hNextParameter) == IPT_C_TRUE) ? IPT_C_TRUE : IPT_C_FALSE));

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_SequenceKey(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter = _hKeyWordElement + 1;

    ucReturn = (
                  (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf6DeviceType == IPT_E_KeyboardDeviceEvent)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf2State == IPT_E_Stopped)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].swDeviceValue == IPT_g_hNextParameter->u_ElementUnion.swKey)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter >= IPT_g_hNextParameter->ucMinCounterInput)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
               ) ? IPT_C_TRUE : IPT_C_FALSE;

    IPT_g_hNextParameter++;
    IPT_g_ulSequenceAnalyseNumber++;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_SequenceKeyEnd(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;

    IPT_g_hNextParameter = _hKeyWordElement + 1;

    ucReturn = (
                  (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf6DeviceType == IPT_E_KeyboardDeviceEvent)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf2State == IPT_E_Stopping)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].swDeviceValue == IPT_g_hNextParameter->u_ElementUnion.swKey)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter >= IPT_g_hNextParameter->ucMinCounterInput)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
               ) ? IPT_C_TRUE : IPT_C_FALSE;

    IPT_g_hNextParameter++;
    IPT_g_ulSequenceAnalyseNumber++;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_SequencePad(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;
    unsigned long ulPadNumber;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    IPT_g_hNextParameter++;

    ucReturn = (
                  (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf6DeviceType == ulPadNumber + IPT_E_Pad00DeviceEvent)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf2State == IPT_E_Stopped)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].swDeviceValue == IPT_g_hNextParameter->u_ElementUnion.swPadAction)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter >= IPT_g_hNextParameter->ucMinCounterInput)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
               ) ? IPT_C_TRUE : IPT_C_FALSE;

    IPT_g_hNextParameter++;
    IPT_g_ulSequenceAnalyseNumber++;

    return (ucReturn);
}

unsigned char __cdecl IPT_fn_bIsKeyWordValid_SequencePadEnd(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;
    unsigned long ulPadNumber;

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    ulPadNumber = IPT_g_hNextParameter->u_ElementUnion.swPadNumber;
    IPT_g_hNextParameter++;

    ucReturn = (
                  (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf6DeviceType == ulPadNumber + IPT_E_Pad00DeviceEvent)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].bf2State == IPT_E_Stopping)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].swDeviceValue == IPT_g_hNextParameter->u_ElementUnion.swPadAction)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter >= IPT_g_hNextParameter->ucMinCounterInput)
                && (IPT_g_hInputStructure.hEventHistoric[IPT_g_ulSequenceAnalyseNumber].ucCounter <= IPT_g_hNextParameter->ucMaxCounterInput)
               ) ? IPT_C_TRUE : IPT_C_FALSE;

    IPT_g_hNextParameter++;
    IPT_g_ulSequenceAnalyseNumber++;

    return (ucReturn);
}

/* 0x00430460 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_MouseAxeValue(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn;
    INO_tdstDevice *hDevice;
    long lAxis, lMinValue, lMaxValue;
    float dfPosition, dfTest;
    long lTest;
    INO_PC_tdstMouseState *p_stMouse;

    if (IPT_PC_g_bMouseEnabled == 0)
    {
        IPT_g_hNextParameter = _hKeyWordElement + 4;
        return IPT_C_FALSE;
    }

    hDevice = IPT_g_hInputStructure.a_hINODevice[IPT_E_MouseDeviceEvent];

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    lAxis = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;

    IPT_g_hNextParameter++;
    lMinValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMin;

    IPT_g_hNextParameter++;
    lMaxValue = IPT_g_hNextParameter->u_ElementUnion.swJoyValueMax;

    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_MouseDeviceEvent] == IPT_C_ActivateMouseDevice)
    {
        switch (lAxis)
        {
            case 0:
                p_stMouse = (INO_PC_tdstMouseState *)hDevice->m_p_stState;
                dfPosition = (float)p_stMouse->lRawX * (1.0f / 255.0f);
                break;
            case 1:
                p_stMouse = (INO_PC_tdstMouseState *)hDevice->m_p_stState;
                dfPosition = (float)p_stMouse->lRawY * (1.0f / 255.0f);
                break;
            case 2:
                p_stMouse = (INO_PC_tdstMouseState *)hDevice->m_p_stState;
                dfPosition = (float)p_stMouse->lRawZ * (1.0f / 255.0f);
                break;
        }
    }

    dfTest = dfPosition * IPT_KW_xJoyAxisScale;
    lTest = (long)dfTest;
    ucReturn = (lTest >= lMinValue && lTest <= lMaxValue) ? IPT_C_TRUE : IPT_C_FALSE;

    if (ucReturn == IPT_C_TRUE)
        IPT_g_h_ActualEntryInput->xAnalogicValue = dfTest;

    IPT_g_hNextParameter++;

    return ucReturn;
}

/* 0x00430540 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_MouseAxePosition(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    unsigned char ucReturn = IPT_C_FALSE;
    INO_tdstDevice *hDevice;
    long lAxis;
    float dfPosition;
    INO_PC_tdstMouseState *p_stMouse;

    if (IPT_PC_g_bMouseEnabled == 0)
    {
        IPT_g_hNextParameter = _hKeyWordElement + 4;
        return IPT_C_FALSE;
    }

    hDevice = IPT_g_hInputStructure.a_hINODevice[IPT_E_MouseDeviceEvent];

    IPT_g_hNextParameter = _hKeyWordElement + 1;
    lAxis = IPT_g_hNextParameter->u_ElementUnion.swJoyAction;

    IPT_g_hNextParameter++;
    IPT_g_hNextParameter++;

    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_MouseDeviceEvent] == IPT_C_ActivateMouseDevice)
    {
        switch (lAxis)
        {
            case 0:
                p_stMouse = (INO_PC_tdstMouseState *)hDevice->m_p_stState;
                dfPosition = p_stMouse->fPosX;
                if ((float)p_stMouse->lRawX * (1.0f / 255.0f) != MTH_C_ZERO)
                    ucReturn = IPT_C_TRUE;
                break;
            case 1:
                p_stMouse = (INO_PC_tdstMouseState *)hDevice->m_p_stState;
                dfPosition = p_stMouse->fPosY;
                if ((float)p_stMouse->lRawY * (1.0f / 255.0f) != MTH_C_ZERO)
                    ucReturn = IPT_C_TRUE;
                break;
        }
    }

    IPT_g_h_ActualEntryInput->xAnalogicValue = dfPosition * IPT_KW_xJoyAxisScale;

    IPT_g_hNextParameter++;

    return ucReturn;
}

/* 0x004305E0 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_MouseJustPressed(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    if (IPT_PC_g_bMouseEnabled == 0)
        IPT_g_hNextParameter = _hKeyWordElement + 2;
    return IPT_C_FALSE;
}

#define IPT_PC_M_ulMouseButtons(hDev)  (((INO_PC_tdstMouseState *)(hDev)->m_p_stState)->ulButtons)
#define IPT_PC_M_ulMousePrevButtons(hDev)                                              \
    (((INO_PC_tdstMouseRecord *)(hDev)->m_pvHistoric)                                    \
        [((hDev)->m_wHistoricHead + (hDev)->m_wHistoricSize - 1) % (hDev)->m_wHistoricSize].ulButtons)
#define IPT_PC_M_bMouseJustReleased(hDev, ulBit) \
    (!(IPT_PC_M_ulMouseButtons(hDev) & (ulBit)) && (IPT_PC_M_ulMousePrevButtons(hDev) & (ulBit)))
#define IPT_PC_M_bMouseCounterInRange(uwAction)                                      \
    (IPT_g_hInputStructure.p_ucPadAndJoyCounter[IPT_E_MouseDeviceEvent][uwAction] >= IPT_g_hNextParameter->ucMinCounterInput \
     && IPT_g_hInputStructure.p_ucPadAndJoyCounter[IPT_E_MouseDeviceEvent][uwAction] <= IPT_g_hNextParameter->ucMaxCounterInput)

/* 0x00430600 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_MouseJustReleased(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    long            bReturn = IPT_C_FALSE;
    INO_tdstDevice *hDev;
    unsigned short  uwAction;

    if (IPT_PC_g_bMouseEnabled == 0)
    {
        IPT_g_hNextParameter = _hKeyWordElement + 2;
        return IPT_C_FALSE;
    }
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_MouseDeviceEvent];
    IPT_g_hNextParameter = _hKeyWordElement + 1;
    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_MouseDeviceEvent] == IPT_C_ActivateMouseDevice)
    {
        uwAction = IPT_g_hNextParameter->u_ElementUnion.swPadAction;
        switch (uwAction)
        {
            case 3: bReturn = IPT_PC_M_bMouseJustReleased(hDev, 1); break;
            case 4: bReturn = IPT_PC_M_bMouseJustReleased(hDev, 2); break;
            case 5: case 6: bReturn = IPT_C_FALSE; break;
            case 7: bReturn = IPT_PC_M_bMouseJustReleased(hDev, 1) || IPT_PC_M_bMouseJustReleased(hDev, 2); break;
            case 8: bReturn = IPT_PC_M_bMouseJustReleased(hDev, 1) && IPT_PC_M_bMouseJustReleased(hDev, 2); break;
        }
        bReturn = bReturn && IPT_PC_M_bMouseCounterInRange(uwAction);
    }
    IPT_g_hNextParameter++;
    return (unsigned char)(bReturn != 0);
}

/* 0x00430790 */
unsigned char __cdecl IPT_fn_bIsKeyWordValid_MousePressed(IPT_tdstKeyWordElement *_hKeyWordElement)
{
    long            bReturn = IPT_C_FALSE;
    INO_tdstDevice *hDev;
    unsigned short  uwAction;

    if (IPT_PC_g_bMouseEnabled == 0)
    {
        IPT_g_hNextParameter = _hKeyWordElement + 2;
        return IPT_C_FALSE;
    }
    hDev = IPT_g_hInputStructure.a_hINODevice[IPT_E_MouseDeviceEvent];
    IPT_g_hNextParameter = _hKeyWordElement + 1;
    if (IPT_g_hInputStructure.p_ucValideAndActiveDevice[IPT_E_MouseDeviceEvent] == IPT_C_ActivateMouseDevice)
    {
        uwAction = IPT_g_hNextParameter->u_ElementUnion.swPadAction;
        switch (uwAction)
        {
            case 3: bReturn = IPT_PC_M_ulMouseButtons(hDev) & 1; break;
            case 4: bReturn = IPT_PC_M_ulMouseButtons(hDev) & 2; break;
            case 5: bReturn = IPT_C_FALSE; break;
            case 6: bReturn = IPT_PC_M_ulMouseButtons(hDev) & 4; break;
            case 7: bReturn = (IPT_PC_M_ulMouseButtons(hDev) & 1) || (IPT_PC_M_ulMouseButtons(hDev) & 2); break;
            case 8: bReturn = (IPT_PC_M_ulMouseButtons(hDev) & 1) && (IPT_PC_M_ulMouseButtons(hDev) & 2); break;
        }
        bReturn = bReturn && IPT_PC_M_bMouseCounterInRange(uwAction);
    }
    IPT_g_hNextParameter++;
    return (unsigned char)(bReturn == IPT_C_TRUE);
}
