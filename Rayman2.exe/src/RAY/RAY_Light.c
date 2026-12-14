#include "AI/AI_types.h"
#include "HIE/HIE_types.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieConst.h"
#include "SPO/HieExt.h"
#include "SCT/SectHand.h"
#include "SCT/Sector.h"
#include "GLI/light.h"
#include "GLI/VisuSet.h"
#include "GLI/Object.h"
#include "ISI/ISI_Ext.h"
#include "IPO/IPOHandl.h"
#include "IPO/IPOProto.h"
#include "PO/POProto.h"
#include "RAY/RAY_Light.h"

/* 0x004B9C78 */
static GEO_tdstColor AI_PC_s_a_stTabColor[10000];

/* 0x00497260 */
void __cdecl RAY_vComputeAllIPOInSector(HIE_tdstSuperObject *p_stNode)
{
    IPO_tdxHandleToInstanciatedPhysicalObject hIPO;
    void          *hPO;
    void          *hVisualSet;
    short          sCount;
    short          sIndex;
    long           lIndex;
    ACP_tdxHandleToRadiosity hRLI;
    float          xThreshold;
    GEO_tdstGeometricObject *hObject;
    HIE_tdstSuperObject *p_stChild;
    ISI_tdstColor *d_stVertexColor;

    HIE_fn_vPushMatrix(p_stNode);
    if ((p_stNode->ulTypeOfLinkedObject & (HIE_C_ulIPO | HIE_C_ulIPO_Mirror)) != 0)
    {
        hIPO = p_stNode->hLinkedObject.p_Void;
        hPO = IPO_fn_hGetPhysicalObject(hIPO);
        hVisualSet = PO_fn_hGetVisualSet(hPO);
        sCount = (short)GLI_lGetVisualSetNumbertOfLOD(hVisualSet);
        hRLI = IPO_fn_hGetRadiosity(hIPO);
        if (hRLI == NULL)
        {
            hRLI = ISI_fn_hCreateISI(sCount);
            if (0 < (int)sCount)
            {
                sIndex = 0;
                do
                {
                    GLI_vGetVisualSetLOD(hVisualSet, (long)sIndex, &xThreshold, &hObject);
                    ISI_fn_hCreateISILOD(hRLI, sIndex, (long)hObject->xNbPoints);
                    sIndex++;
                } while ((int)sIndex < (int)sCount);
            }
            IPO_fn_vSetRadiosity(hIPO, hRLI);
        }

        if (0 < (int)sCount)
        {
            lIndex = 0;
            do
            {
                GLI_vGetVisualSetLOD(hVisualSet, lIndex, &xThreshold, &hObject);
                GLI_xComputeLightForObject(hObject, AI_PC_s_a_stTabColor);
                sIndex = ISI_fn_xGetNbVertexRLILOD(hRLI, (short)lIndex);
                d_stVertexColor = ISI_fn_dGetVertexRLILOD(hRLI, (short)lIndex);
                ISI_ColGEOToISI((short *)d_stVertexColor, &AI_PC_s_a_stTabColor[0].xR, (long)sIndex);
                lIndex++;
            } while (lIndex < (long)sCount);
        }
    }
    for (p_stChild = p_stNode->hFirstElementDyn; p_stChild != NULL; p_stChild = p_stChild->hNextBrotherDyn)
    {
        RAY_vComputeAllIPOInSector(p_stChild);
    }
    HIE_fn_vPopMatrix();
}

/* 0x004973A0 */
void __cdecl RAY_vComputeAllSectorRec(HIE_tdstSuperObject *p_stSuperObj)
{
    SECT_tdxHandleOfElementLstStaticLights hStaticLightsElement;
    struct GLI_tdstLight_                 *hLight;
    HIE_tdstSuperObject *p_stChild;
    ACP_tdxIndex   xNbLights;
    long           lCount;

    HIE_fn_vPushMatrix(p_stSuperObj);
    if (p_stSuperObj->ulTypeOfLinkedObject == HIE_C_ulSector)
    {
        GLI_vClearListOfLightInViewport(NULL);
        lCount = LST2_M_StaticGetNumberOfElements(&((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(p_stSuperObj))->stListOfStaticLights);
        hStaticLightsElement = LST2_M_StaticGetFirstElement(&((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(p_stSuperObj))->stListOfStaticLights);
        xNbLights = (ACP_tdxIndex)lCount;
        if (0 < (ACP_tdxIndex)lCount)
        {
            lCount = xNbLights;
            do
            {
                hLight = hStaticLightsElement->hStaticLights;
                if ((GLI_ucGetObjectLighted(hLight) & 1) != 0)
                {
                    GLI_vAddLightToViewport(NULL, hLight);
                }
                hStaticLightsElement = LST2_M_StaticGetNextElement(hStaticLightsElement);
                lCount--;
            } while (lCount != 0);
        }
        p_stChild = p_stSuperObj->hFirstElementDyn;
        if (p_stChild != NULL)
        {
            do
            {
                RAY_vComputeAllIPOInSector(p_stChild);
                p_stChild = p_stChild->hNextBrotherDyn;
            } while (p_stChild != NULL);
            HIE_fn_vPopMatrix();
            return;
        }
    }
    else
    {
        for (p_stChild = p_stSuperObj->hFirstElementDyn; p_stChild != NULL; p_stChild = p_stChild->hNextBrotherDyn)
        {
            RAY_vComputeAllSector(p_stChild);
        }
    }
    HIE_fn_vPopMatrix();
}

/* 0x00497440 */
void __cdecl RAY_vComputeAllSector(HIE_tdstSuperObject *p_stSuperObj)
{
    HIE_fn_bLoadIdentity();
    HIE_fn_vInvalidateAllGlobalMatrices();
    GLI_vResetTableOfActiveLightsForChar(1);
    RAY_vComputeAllSectorRec(p_stSuperObj);
    HIE_fn_vPopMatrix();
}
