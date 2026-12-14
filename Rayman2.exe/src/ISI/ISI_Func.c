#include "HIE/HIE_types.h"
#include "HIE/HieSpObj.h"
#include "POS/POS_types.h"
#include "POS/PosProto.h"
#include "MTH/MTH_flt.h"
#include "GEO/GEO_types.h"
#include "GEO/GeoBdVol.h"
#include "GLI/light.h"
#include "GLI/misc_trivial.h"
#include "GLI/sprite.h"
#include "GLI/watrplan.h"
#include "GLI/Object.h"
#include "HIE/HIE_globals.h"
#include "PO/POProto.h"
#include "IPO/IPOProto.h"
#include "GLI/VisuSet.h"
#include "GEO/GEO_globals.h"
#include "MMG/MMG_alloc.h"
#include "MMG/MMG_pubaccess.h"
#include "ERM/CpaError.h"
#include "GEO/ErrGEO.h"
#include "GLD/GLD_Pub.h"
#include "GEO/Culling.h"
#include "GLI/Vpt3D.h"
#include "HDL/HDL.h"
#include "GLI/GLI_BigGlobals.h"
#include "SPO/HieDrw.h"
#include "GLI/GLI_Defn.h"

/* 0x00514D60 */
extern MTH_tdxReal HiePick_VoidReal;

#include "GAM/Actions/StdGame.h"

#include "SPO/HieExt.h"

#define HIE_g_p_MmgPoolRangeLo (MMG_g_p_GmtPalBlockInfo->p_cBeginBlock)
#define HIE_g_p_MmgPoolRangeHi (MMG_g_p_GmtPalBlockInfo->p_cEndBlock)

#include "ISI/ISI_Ext.h"
#include "ISI/ISI_Func.h"

#include "GLI/VisuSet.h"

#include "GLI/VisuS_st.h"

#include "GAM/GAM_types.h"
#include "SPO/HieMtStk.h"

/* 0x00430E30 */
ISI_tdstColor *ISI_fn_hCreateISILOD(ACP_tdxHandleToRadiosity hRLI, ACP_tdxIndex xLOD, long lNbVertices)
{
    ISI_tdstLODRLI *pstEntry;
    short          sCount;
    unsigned long  ulCount;
    unsigned long  ulBytes;
    unsigned long *pulResult;
    unsigned long *pulWrite;
    unsigned short *pusWrite;
    long           lDwords;

    pstEntry = ISI_M_p_stGetRLI(hRLI)->d_stLODRLI + xLOD;
    sCount = (short)lNbVertices;
    pstEntry->xNbVertices = sCount;
    ulCount = (unsigned long)(long)sCount;
    ulBytes = ulCount * 8;
    pulResult = (unsigned long *)lNbVertices;

    if (ulBytes != 0)
    {
        if (GEO_g_bDynamicAllocation != 2) {
            Mmg_fn_v_SetModeAlloc(g_ucGEOModuleId, g_ucGEOMMemMallocMode, 0);
            pulResult = (unsigned long *)fn_p_vGenAlloc(ulBytes, 0);
        }
        if (GEO_g_bDynamicAllocation == 2) {
dynamic_alloc:
            Erm_M_ClearLastError(C_ucErmDefaultChannel);
            if (GEO_g_bDynamicAllocation == 1) {
                Erm_M_UpdateLastError(GEO, C_ucErmDefaultChannel, E_uwGEODebugDynamicAllocation, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
                Erm_M_ClearLastError(C_ucErmDefaultChannel);
                GEO_g_bDynamicAllocation = 2;
            }
            Mmg_fn_v_SetModeAlloc(g_ucGEOModuleId, 0xff, 0);
            pulResult = (unsigned long *)fn_p_vGenAlloc(ulBytes, 0);
check_null:
            if (pulResult == NULL) {
                Erm_M_ClearLastError(C_ucErmDefaultChannel);
                Erm_M_UpdateLastError(GEO, C_ucErmDefaultChannel, E_uwGEONotEnoughtMemory, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
            }
        } else {
            if (GEO_g_bDynamicAllocation != 1) goto check_null;
            if (pulResult == NULL) goto dynamic_alloc;
        }

        pulWrite = pulResult;
        for (lDwords = (long)((ulCount & 0x1fffffffUL) << 1); lDwords != 0; lDwords--) {
            *pulWrite = 0;
            pulWrite++;
        }
    }

    pstEntry->d_stVertexColor = (ISI_tdstColor *)pulResult;
    if (0 < sCount) {
        pusWrite = (unsigned short *)pulResult;
        do {
            pusWrite[0] = 0;
            pusWrite[1] = 0;
            pusWrite[2] = 0;
            pusWrite[3] = 0;
            pusWrite += 4;
            ulCount--;
        } while (ulCount != 0);
    }
    return (ISI_tdstColor *)pulResult;
}

/* 0x00430F90 */
ACP_tdxHandleToRadiosity ISI_fn_hCreateISI(ACP_tdxIndex xNbLOD)
{
    short        *psTable;
    unsigned long ulCount;
    unsigned long ulBytes;
    long          i;
    unsigned long *pulWord;
    unsigned char *pucByte;
    ACP_tdxHandleToRadiosity hRLI;
    ISI_tdstLODRLI *p_stEntry;

    psTable = NULL;
    if (GEO_g_bDynamicAllocation != 2) {
        Mmg_fn_v_SetModeAlloc(g_ucGEOModuleId, g_ucGEOMMemMallocMode, 0);
        psTable = (short *)fn_p_vGenAlloc(8, 0);
    }
    if (GEO_g_bDynamicAllocation == 2) {
fallback_header:
        Erm_M_ClearLastError(C_ucErmDefaultChannel);
        if (GEO_g_bDynamicAllocation == 1) {
            Erm_M_UpdateLastError(GEO, C_ucErmDefaultChannel, E_uwGEODebugDynamicAllocation, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
            Erm_M_ClearLastError(C_ucErmDefaultChannel);
            GEO_g_bDynamicAllocation = 2;
        }
        Mmg_fn_v_SetModeAlloc(g_ucGEOModuleId, 0xff, 0);
        psTable = (short *)fn_p_vGenAlloc(8, 0);
    } else if (GEO_g_bDynamicAllocation == 1) {
        if (psTable != NULL) goto fill_header;
        goto fallback_header;
    }
    if (psTable == NULL) {
        Erm_M_ClearLastError(C_ucErmDefaultChannel);
        Erm_M_UpdateLastError(GEO, C_ucErmDefaultChannel, E_uwGEONotEnoughtMemory, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
    }

fill_header:
    psTable[0] = 0;
    psTable[1] = 0;
    psTable[2] = 0;
    psTable[3] = 0;
    ulCount = (unsigned long)(long)xNbLOD;
    psTable[0] = xNbLOD;
    hRLI = (ACP_tdxHandleToRadiosity)psTable;
    ulBytes = ulCount * sizeof(ISI_tdstLODRLI);
    if (ulBytes == 0) goto entries_done;

    if (GEO_g_bDynamicAllocation != 2) {
        Mmg_fn_v_SetModeAlloc(g_ucGEOModuleId, g_ucGEOMMemMallocMode, 0);
        ISI_M_p_stGetRLI(hRLI)->d_stLODRLI = fn_p_vGenAlloc(ulBytes, 0);
    }
    if (GEO_g_bDynamicAllocation == 2) {
fallback_entries:
        Erm_M_ClearLastError(C_ucErmDefaultChannel);
        if (GEO_g_bDynamicAllocation == 1) {
            Erm_M_UpdateLastError(GEO, C_ucErmDefaultChannel, E_uwGEODebugDynamicAllocation, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
            Erm_M_ClearLastError(C_ucErmDefaultChannel);
            GEO_g_bDynamicAllocation = 2;
        }
        Mmg_fn_v_SetModeAlloc(g_ucGEOModuleId, 0xff, 0);
        ISI_M_p_stGetRLI(hRLI)->d_stLODRLI = fn_p_vGenAlloc(ulBytes, 0);
    } else if (GEO_g_bDynamicAllocation == 1) {
        if (ISI_M_p_stGetRLI(hRLI)->d_stLODRLI != NULL) goto zero_entries;
        goto fallback_entries;
    }
    if (ISI_M_p_stGetRLI(hRLI)->d_stLODRLI == NULL) {
        Erm_M_ClearLastError(C_ucErmDefaultChannel);
        Erm_M_UpdateLastError(GEO, C_ucErmDefaultChannel, E_uwGEONotEnoughtMemory, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
    }

zero_entries:
    pulWord = (unsigned long *)ISI_M_p_stGetRLI(hRLI)->d_stLODRLI;
    for (i = (long)(ulBytes >> 2); i != 0; i--) {
        *pulWord++ = 0;
    }
    pucByte = (unsigned char *)pulWord;
    for (i = (long)(ulBytes & 3); i != 0; i--) {
        *pucByte++ = 0;
    }

entries_done:
    if (0 < xNbLOD) {
        p_stEntry = ISI_M_p_stGetRLI(hRLI)->d_stLODRLI;
        do {
            ulCount = ulCount - 1;
            p_stEntry->xNbVertices = 0;
            p_stEntry->d_stVertexColor = NULL;
            p_stEntry++;
        } while (ulCount != 0);
    }
    return hRLI;
}

/* 0x004311B0 */
void ISI_fn_vFreeISI(ACP_tdxHandleToRadiosity hRLI)
{
    short  sIndex;
    long   lOffset;
    void  *pEntry;

    sIndex = 0;
    if (0 < ISI_M_p_stGetRLI(hRLI)->xNbLOD) {
        do {
            lOffset = (long)sIndex * 8;
            pEntry = ((ISI_tdstLODRLI *)((char *)ISI_M_p_stGetRLI(hRLI)->d_stLODRLI + lOffset))->d_stVertexColor;
            if (pEntry != NULL) {
                Mmg_fn_v_SetModeAlloc(g_ucGEOModuleId, g_ucGEOMMemMallocMode, 0);
                if (GEO_g_bDynamicAllocation != '\0') {
                    Mmg_fn_vGiveInformationBlock(g_ucGEOModuleId, g_ucGEOMMemMallocMode,
                                                 (void *)MMG_g_p_GmtPalBlockInfo);
                    if (pEntry < (void *)HIE_g_p_MmgPoolRangeLo ||
                        pEntry > (void *)HIE_g_p_MmgPoolRangeHi) {
                        Mmg_fn_v_SetModeAlloc(g_ucGEOModuleId, 0xff, 0);
                    }
                }
                fn_vGenFree(pEntry, 0);
                if (Erm_fn_uwCheckError(g_ucMmgModuleId, 0) != 0) {
                    Erm_M_ClearLastError(C_ucErmDefaultChannel);
                    Erm_M_UpdateLastError(GEO, C_ucErmDefaultChannel, E_uwGEOCanNotFree, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
                }
                ((ISI_tdstLODRLI *)((char *)ISI_M_p_stGetRLI(hRLI)->d_stLODRLI + lOffset))->d_stVertexColor = NULL;
            }
            sIndex = (short)(sIndex + 1);
        } while (sIndex < ISI_M_p_stGetRLI(hRLI)->xNbLOD);
    }

    Mmg_fn_v_SetModeAlloc(g_ucGEOModuleId, g_ucGEOMMemMallocMode, 0);
    if (GEO_g_bDynamicAllocation != '\0') {
        Mmg_fn_vGiveInformationBlock(g_ucGEOModuleId, g_ucGEOMMemMallocMode,
                                     (void *)MMG_g_p_GmtPalBlockInfo);
        if ((void *)ISI_M_p_stGetRLI(hRLI)->d_stLODRLI < (void *)HIE_g_p_MmgPoolRangeLo ||
            (void *)ISI_M_p_stGetRLI(hRLI)->d_stLODRLI > (void *)HIE_g_p_MmgPoolRangeHi) {
            Mmg_fn_v_SetModeAlloc(g_ucGEOModuleId, 0xff, 0);
        }
    }
    fn_vGenFree(ISI_M_p_stGetRLI(hRLI)->d_stLODRLI, 0);
    if (Erm_fn_uwCheckError(g_ucMmgModuleId, 0) != 0) {
        Erm_M_ClearLastError(C_ucErmDefaultChannel);
        Erm_M_UpdateLastError(GEO, C_ucErmDefaultChannel, E_uwGEOCanNotFree, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
    }
    ISI_M_p_stGetRLI(hRLI)->d_stLODRLI = NULL;

    Mmg_fn_v_SetModeAlloc(g_ucGEOModuleId, g_ucGEOMMemMallocMode, 0);
    if (GEO_g_bDynamicAllocation != '\0') {
        Mmg_fn_vGiveInformationBlock(g_ucGEOModuleId, g_ucGEOMMemMallocMode,
                                     (void *)MMG_g_p_GmtPalBlockInfo);
        if ((void *)hRLI < (void *)HIE_g_p_MmgPoolRangeLo ||
            (void *)hRLI > (void *)HIE_g_p_MmgPoolRangeHi) {
            Mmg_fn_v_SetModeAlloc(g_ucGEOModuleId, 0xff, 0);
        }
    }
    fn_vGenFree(hRLI, 0);
    if (Erm_fn_uwCheckError(g_ucMmgModuleId, 0) != 0) {
        Erm_M_ClearLastError(C_ucErmDefaultChannel);
        Erm_M_UpdateLastError(GEO, C_ucErmDefaultChannel, E_uwGEOCanNotFree, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
    }
}

/* 0x00431400 */
void ISI_ColISIToGEO(float *pfDst, const short *psSrc, long lCount)
{
    float       *pfEnd;
    float       *pf;
    const short *ps;

    pfEnd = pfDst + lCount * 4;
    pf    = pfDst;
    ps    = psSrc;
    if (pf < pfEnd)
    {
        do
        {
            *pf++ = (float)*ps++ * 0.00390625f;
            *pf++ = (float)*ps++ * 0.00390625f;
            *pf++ = (float)*ps++ * 0.00390625f;
            *pf++ = (float)*ps++ * 0.00390625f;
        } while (pf < pfEnd);
    }
}

/* 0x00431490 */
void ISI_ColGEOToISI(short *psDst, const float *pfSrc, long lCount)
{
    long lX;
    long lY;
    long lZ;
    long lW;
    long lLeft;

    lLeft = lCount;
    if (lLeft != 0)
    {
        do
        {
            lX = (long)(pfSrc[0] * ISI_tdxColorCompFac);
            lY = (long)(pfSrc[1] * ISI_tdxColorCompFac);
            lZ = (long)(pfSrc[2] * ISI_tdxColorCompFac);
            lW = (long)(pfSrc[3] * ISI_tdxColorCompFac);
            if (lX < ISI_tdxColorCompMin) lX = ISI_tdxColorCompMin; else if (lX > ISI_tdxColorCompMax) lX = ISI_tdxColorCompMax;
            if (lY < ISI_tdxColorCompMin) lY = ISI_tdxColorCompMin; else if (lY > ISI_tdxColorCompMax) lY = ISI_tdxColorCompMax;
            if (lZ < ISI_tdxColorCompMin) lZ = ISI_tdxColorCompMin; else if (lZ > ISI_tdxColorCompMax) lZ = ISI_tdxColorCompMax;
            if (lW < ISI_tdxColorCompMin) lW = ISI_tdxColorCompMin; else if (lW > ISI_tdxColorCompMax) lW = ISI_tdxColorCompMax;
            psDst[0] = (short)lX;
            psDst[1] = (short)lY;
            psDst[2] = (short)lZ;
            psDst[3] = (short)lW;
            psDst += 4;
            pfSrc += 4;
            lLeft--;
        } while (lLeft != 0);
    }
}

/* 0x004315a0 */
ACP_tdxIndex ISI_fn_xGetNbLOD(ACP_tdxHandleToRadiosity hRLI)
{
    return ISI_M_p_stGetRLI(hRLI)->xNbLOD;
}

/* 0x004315B0 */
ACP_tdxIndex __cdecl ISI_fn_xGetNbVertexRLILOD(ACP_tdxHandleToRadiosity hRLI, ACP_tdxIndex xLOD)
{
    return ISI_M_p_stGetRLI(hRLI)->d_stLODRLI[xLOD].xNbVertices;
}

/* 0x004315d0 */
ISI_tdstColor *ISI_fn_dGetVertexRLILOD(ACP_tdxHandleToRadiosity hRLI, ACP_tdxIndex xLOD)
{
    return ISI_M_p_stGetRLI(hRLI)->d_stLODRLI[xLOD].d_stVertexColor;
}

/* 0x004315F0 */
ACP_tdxHandleToRadiosity ISI_hComputeBlendRLI(ACP_tdxHandleToRadiosity psSrcA, ACP_tdxHandleToRadiosity psSrcB, void *p_vIndex, float xBlend)
{
    ACP_tdxHandleToRadiosity psDst;
    ISI_tdstLODRLI *p_stDst;
    ISI_tdstLODRLI *p_stSrcA;
    ISI_tdstLODRLI *p_stSrcB;
    short         *psA;
    short         *psB;
    short         *psD;
    void          *pBlock;
    ACP_tdxIndex   xIndex;
    short          sCount;
    unsigned long  ulBytes;
    long           i;
    unsigned long *pulWord;
    unsigned char *pucByte;
    float          xOneMinus;

    psDst = ISI_fn_hCreateISI(ISI_M_p_stGetRLI(psSrcA)->xNbLOD);
    xIndex = (ACP_tdxIndex)(long)p_vIndex;
    p_stDst  = &ISI_M_p_stGetRLI(psDst)->d_stLODRLI[xIndex];
    p_stSrcA = &ISI_M_p_stGetRLI(psSrcA)->d_stLODRLI[xIndex];
    p_stSrcB = &ISI_M_p_stGetRLI(psSrcB)->d_stLODRLI[xIndex];

    sCount = p_stSrcA->xNbVertices;
    p_stDst->xNbVertices = sCount;
    ulBytes = (unsigned long)((long)sCount * 8);
    pBlock = p_vIndex;

    if (ulBytes != 0) {
        if (GEO_g_bDynamicAllocation != 2) {
            Mmg_fn_v_SetModeAlloc(g_ucGEOModuleId, g_ucGEOMMemMallocMode, 0);
            pBlock = fn_p_vGenAlloc(ulBytes, 0);
        }
        if (GEO_g_bDynamicAllocation == 2) {
fallback_blend:
            Erm_M_ClearLastError(C_ucErmDefaultChannel);
            if (GEO_g_bDynamicAllocation == 1) {
                Erm_M_UpdateLastError(GEO, C_ucErmDefaultChannel, E_uwGEODebugDynamicAllocation, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
                Erm_M_ClearLastError(C_ucErmDefaultChannel);
                GEO_g_bDynamicAllocation = 2;
            }
            Mmg_fn_v_SetModeAlloc(g_ucGEOModuleId, 0xff, 0);
            pBlock = fn_p_vGenAlloc(ulBytes, 0);
        } else if (GEO_g_bDynamicAllocation == 1) {
            if (pBlock != NULL) goto zero_blend;
            goto fallback_blend;
        }
        if (pBlock == NULL) {
            Erm_M_ClearLastError(C_ucErmDefaultChannel);
            Erm_M_UpdateLastError(GEO, C_ucErmDefaultChannel, E_uwGEONotEnoughtMemory, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
        }

zero_blend:
        pulWord = (unsigned long *)pBlock;
        for (i = (long)(ulBytes >> 2); i != 0; i--) {
            *pulWord++ = 0;
        }
        pucByte = (unsigned char *)pulWord;
        for (i = (long)(ulBytes & 3); i != 0; i--) {
            *pucByte++ = 0;
        }
    }

    p_stDst->d_stVertexColor = (ISI_tdstColor *)pBlock;
    psA = (short *)p_stSrcA->d_stVertexColor;
    psB = (short *)p_stSrcB->d_stVertexColor;
    psD = (short *)pBlock;
    xOneMinus = 1.0f - xBlend;

    if (sCount > 0) {
        for (i = (long)sCount; i != 0; i--) {
            psD[0] = (short)((float)psB[0] * xBlend + (float)psA[0] * xOneMinus);
            psD[1] = (short)((float)psB[1] * xBlend + (float)psA[1] * xOneMinus);
            psD[2] = (short)((float)psB[2] * xBlend + (float)psA[2] * xOneMinus);
            psD[3] = (short)((float)psB[3] * xBlend + (float)psA[3] * xOneMinus);
            psA = psA + 4;
            psB = psB + 4;
            psD = psD + 4;
        }
    }
    return psDst;
}

#include "GAM/Actions/MSlight.h"
#include "GLI/light.h"

#pragma optimize("y", off)
#pragma optimize("", on)

#include "GAM/Actions/3dData.h"

#pragma optimize("y", off)

#define SPO_M_UpdateLightsBeforeSending(_hSO,_hLight,_hVpt) \
{                                                           \
    if (((_hSO)->ulFlags & HIE_C_Flag_ExcluLight))          \
        GLI_xSetViewportLightsOnOff(0);                     \
    _hLight=HIE_fn_hGetSuperObjectLight(_hSO);              \
    if(_hLight)                                             \
        GLI_vAddLightToViewport(_hVpt,_hLight);             \
}

#define SPO_M_UpdateLightsAfterSending(_hSO,_hLight,_hVpt)  \
{                                                           \
    if(_hLight)                                             \
    {                                                       \
        GLI_vPopLightsInViewport(_hVpt , 1);                \
    }                                                       \
    if (((_hSO)->ulFlags & HIE_C_Flag_ExcluLight))          \
        GLI_xSetViewportLightsOnOff(1);                     \
}
#pragma optimize("", on)

#pragma optimize("y", off)
#pragma optimize("", on)
