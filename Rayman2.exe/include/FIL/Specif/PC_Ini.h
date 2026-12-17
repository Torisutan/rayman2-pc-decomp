#ifndef __FIL_SPECIF_PC_INI_H__
#define __FIL_SPECIF_PC_INI_H__

#define FIL_PC_M_ulGetProfileString(szSection, szKey, szDefault, szOut, ulSize, szIniPath) \
    GetPrivateProfileStringA((szSection), (szKey), (szDefault), (szOut), (ulSize), (szIniPath))
#define FIL_PC_M_bWriteProfileString(szSection, szKey, szValue, szIniPath) \
    WritePrivateProfileStringA((szSection), (szKey), (szValue), (szIniPath))

#define FIL_PC_M_ulGetTempPath(ulSize, szOut) GetTempPathA((ulSize), (szOut))

#endif
