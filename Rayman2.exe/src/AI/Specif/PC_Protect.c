#include <string.h>
#include "MMG/MMG_globals.h"
#include "MMG/SNA_reloc.h"
#include "AI/AI_types.h"
#include "AI/AI_Struc.h"
#include "AI/DsgMem.h"
#include "GAM/GAM_types.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/GAM_globals.h"

#include "AI/ProtVar.h"

void *MMG_PC_g_pvTamperResumeA;   /* 0x00510E14 */
void *MMG_PC_g_pvTamperExitA;     /* 0x00510C54 */
void *MMG_PC_g_pvTamperResumeB;   /* 0x00510E10 */
void *MMG_PC_g_pvTamperExitB;     /* 0x00510C50 */
void *MMG_PC_g_pvTamperResumeC;   /* 0x00510E0C */
void *MMG_PC_g_pvTamperExitC;     /* 0x00510C4C */

#define MMG_PC_C_lTamperIntelligenceShift  0x60
#define MMG_PC_C_lTamperDsgMemShift        0x78

void __cdecl MMG_PC_fn_vTamperRandomEntry(void)
{
    HIE_tdstSuperObject *p_stRoot;
    HIE_tdstSuperObject *p_stHead;
    HIE_tdstSuperObject *p_stNode;
    struct tdstEngineObject_ *p_stObj;
    MS_tdxHandleToStandardGame hStdGame;
    MS_tdxHandleToBrain hBrain;
    AI_tdstMind *p_stMind;
    int iCount;
    int iRand;
    int iLeft;
    unsigned int ulS;
    unsigned int ulNext;

    if (SNA_g_lProtectionGate != 0) {
        __asm { mov dword ptr [MMG_PC_g_pvTamperResumeB], offset L_pc_body2 }
        __asm { mov dword ptr [MMG_PC_g_pvTamperExitB], offset L_pc_ret2 }
        return;
    }
L_pc_body2:
    p_stRoot = gp_stDynamicWorld;
    iCount = p_stRoot->lNumberOfElementsDyn;
    if (iCount != 0) {
        ulS = MMG_g_ulLCGState ^ 0x75bd924u;
        ulNext = ulS * 0x41a7u + (unsigned int)(((int)ulS / 0x1f31d) * -0x7fffffff);
        MMG_g_ulLCGState = ulNext;
        if ((int)MMG_g_ulLCGState < 0) {
            MMG_g_ulLCGState = MMG_g_ulLCGState + 0x7fffffffu;
        }
        iRand = (int)MMG_g_ulLCGState % iCount;
    } else {
        iRand = 0;
    }
    p_stHead = p_stRoot->hFirstElementDyn;
    iLeft = iRand;
    for (;;) {
        p_stNode = p_stHead;
        while (p_stNode != 0) {
            p_stObj = (struct tdstEngineObject_ *)p_stNode->hLinkedObject.p_Void;
            hStdGame = p_stObj->h_StandardGame;
            if (hStdGame != 0 && (hStdGame->ulCustomBits & GAM_C_CustBitNoAI) == 0) {
                hBrain = p_stObj->h_Brain;
                if (hBrain != 0) {
                    p_stMind = hBrain->p_stMind;
                    if (p_stMind != 0) {
                        if (iLeft == 0) {
                            p_stMind->p_stIntelligence = (struct AI_tdstIntelligence_ *)
                                ((char *)p_stMind->p_stIntelligence + MMG_PC_C_lTamperIntelligenceShift);
                            p_stMind->p_stDsgMem = (struct AI_tdstDsgMem_ *)
                                ((char *)p_stMind->p_stDsgMem + MMG_PC_C_lTamperDsgMemShift);
L_pc_ret2:
                            return;
                        }
                        iLeft = iLeft - 1;
                    }
                }
            }
            p_stNode = p_stNode->hNextBrotherDyn;
        }
    }
}

#define M_ulApi(i)  (MMG_PC_g_a_stImport[i].ulPtrXorKey ^ MMG_PC_g_a_stImport[i].ulKey)

void __cdecl MMG_PC_fn_vFillTamperApiTable(unsigned long *_p_ulTable)
{
    _p_ulTable[6]  = (unsigned long)strchr;
    _p_ulTable[13] = M_ulApi(32);
    _p_ulTable[2]  = M_ulApi(8);
    _p_ulTable[7]  = M_ulApi(31);
    _p_ulTable[0]  = M_ulApi(11);
    _p_ulTable[4]  = M_ulApi(15);
    _p_ulTable[10] = M_ulApi(16);
    _p_ulTable[3]  = M_ulApi(28);
    _p_ulTable[14] = M_ulApi(29);
    _p_ulTable[5]  = M_ulApi(30);
    _p_ulTable[15] = M_ulApi(33);
    _p_ulTable[9]  = M_ulApi(34);
    _p_ulTable[8]  = M_ulApi(18);
    _p_ulTable[11] = (unsigned long)MMG_PC_fn_ulCountExporters;
    _p_ulTable[12] = (unsigned long)MMG_PC_fn_ulGetExeIatDelta;
    _p_ulTable[1]  = (unsigned long)MMG_PC_fn_vTamperRandomEntry;
}

#pragma optimize("y", off)

void __cdecl MMG_PC_fn_vInstallTableDsgVars(AI_tdstMind *p_stMind)
{
    AI_tdstGetSetParam stVal;
    unsigned long ulSlot;
    unsigned long ulIdx;
    long *p_lDst1;
    long *p_lDst2;

    if (SNA_g_lProtectionGate != 0) {
        __asm { mov dword ptr [MMG_PC_g_pvTamperResumeA], offset L_pc_body }
        __asm { mov dword ptr [MMG_PC_g_pvTamperExitA], offset L_pc_epi }
        return;
    }
L_pc_body:
    if (p_stMind != NULL) {
        if (fn_ucGetDsgVarInteger((long *)M_GetDsgVarAddrDefault(p_stMind, 0), 0, &stVal) == 1
            && stVal.uParam.lValue == 0) {
            *(unsigned char *)&ulSlot = 0;
            p_lDst1 = (long *)M_GetDsgVarAddrDefault(p_stMind, 1);
            p_lDst2 = (long *)M_GetDsgVarAddrDefault(p_stMind, 3);
            if (SNA_g_ulTableIndex > 0) {
                ulIdx = 0;
                do {
                    stVal.uParam.lValue = (long)SNA_PC_g_a_ulTableKey[ulIdx];
                    stVal.eType = 6;
                    fn_ucSetDsgVarArray(p_lDst1, ulSlot, &stVal);
                    stVal.uParam.lValue = (long)SNA_PC_g_a_ulTableState[ulIdx];
                    stVal.eType = 6;
                    fn_ucSetDsgVarArray(p_lDst2, ulSlot, &stVal);
                    *(unsigned char *)&ulSlot += 1;
                    ulIdx = ulSlot & 0xffu;
                } while (ulIdx < SNA_g_ulTableIndex);
            }
            stVal.uParam.lValue = (long)SNA_g_ulTableIndex;
            stVal.eType = 6;
            fn_ucSetDsgVarInteger((long *)M_GetDsgVarAddrDefault(p_stMind, 2), 0, &stVal);
        }
    }
L_pc_epi:;
}

#pragma optimize("", on)

#undef M_ulApi

typedef unsigned long (__cdecl *MMG_PC_tdpfnTamperBlock)(unsigned char *p_ucDst, unsigned long *p_ulTable);

#pragma optimize("", off)

void __cdecl MMG_PC_fn_vRunTamperCodeBlock(AI_tdstMind *p_stMind)
{

    AI_tdstGetSetParam a;
    volatile unsigned long b;
    volatile long c;
    volatile unsigned long d;
    volatile unsigned long e;
    volatile unsigned long f;
    volatile unsigned long g;
    unsigned long h[16];
    volatile unsigned long i;
    volatile unsigned long j;
    volatile long k;
    volatile unsigned long l;
    volatile unsigned long m;
    volatile unsigned long n;
    volatile unsigned long o;

    if (SNA_g_lProtectionGate != 0) {
        __asm { mov dword ptr [MMG_PC_g_pvTamperResumeC], offset L_pc_body3 }
        __asm { mov dword ptr [MMG_PC_g_pvTamperExitC], offset L_pc_epi3 }
        goto L_pc_epi3;
    }
L_pc_body3:
    if (p_stMind != NULL) {
        unsigned long x, y;
        /* 0x004673A0 */
        b = (unsigned long)M_GetDsgVarAddrInit(p_stMind, 0);
        if (b != 0
            && fn_ucGetDsgVarInteger((long *)b, 0, &a) == 1
            && (c = a.uParam.lValue, c == 2)) {
            m = (unsigned long)((tdstArray1 *)M_GetDsgVarAddrInit(p_stMind, 1))->d_ArrayElement;
            l = (unsigned long)((tdstArray1 *)M_GetDsgVarAddrInit(p_stMind, 3))->d_ArrayElement;
            g = (unsigned long)M_GetDsgVarAddrInit(p_stMind, 2);
            f = (unsigned long)M_GetDsgVarAddrInit(p_stMind, 4);
            j = (unsigned long)M_GetDsgVarAddrInit(p_stMind, 5);

            e = m;
            i = 0x00ec8b55UL;
            e = m;
            d = *(unsigned long *)e ^ (*(unsigned long *)e | i);
            while (e < g) {
                n = *(unsigned long *)e;
                *(unsigned long *)e = *(unsigned long *)e ^ d;
                d = n;
                e += 4;
            }

            MMG_PC_fn_vFillTamperApiTable(h);

            e = l;
            while (e < f) {
                o = *(unsigned long *)e;
                *(unsigned long *)e = *(unsigned long *)e ^ d;
                d = o;
                e += 4;
            }

            fn_ucGetDsgVarInteger((long *)j, 0, &a);
            if (a.uParam.lValue != 0) {
                *(unsigned char *)l = (unsigned char)g_cCDROM;
            }

            k = (long)((MMG_PC_tdpfnTamperBlock)m)((unsigned char *)l, h);

            while (m < g) {
                *(unsigned char *)m = (unsigned char)MMG_PC_fn_ulStepLcgState();
                m += 1;
            }

            a.uParam.lValue = k;
            a.eType = 6;

            while (l < f) {
                *(unsigned char *)l = (unsigned char)MMG_PC_fn_ulStepLcgState();
                l += 1;
            }

            fn_ucSetDsgVarInteger((long *)f, 0, &a);
        }
    }
L_pc_epi3:;
}

#pragma optimize("", on)
