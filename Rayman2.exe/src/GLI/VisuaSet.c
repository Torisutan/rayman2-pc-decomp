#include <stddef.h>
#include "GLI/VisuSet.h"
#include "TMP/Tmp_Ext.h"

#include "ACP/ACP_types.h"
#include "GLI/VisuS_st.h"

/* 0x0042AE70 */
GEO_tdxHandleToVisualSet GLI_p_stCreateTMPVisualSet(long lNbLOD)
{
    GEO_tdstVisualSet *p_stLocalVS;
    ACP_tdxIndex xLodCounter;

    p_stLocalVS = (GEO_tdstVisualSet *)TMP_M_p_Malloc(sizeof(GEO_tdstVisualSet));
    if (p_stLocalVS == NULL) return(NULL);

    p_stLocalVS->d_xThresholdsTable = (MTH_tdxReal *)TMP_M_p_Malloc(sizeof(MTH_tdxReal) * lNbLOD);
    if (p_stLocalVS->d_xThresholdsTable == NULL) return(NULL);

    p_stLocalVS->d_p_stLodDefinitions = (struct GEO_tdstGeometricObject_ **)TMP_M_p_Malloc(sizeof(struct GEO_tdstGeometricObject_ *) * lNbLOD);
    if (p_stLocalVS->d_p_stLodDefinitions == NULL) return(NULL);

    p_stLocalVS->xNbLodDefinitions = lNbLOD;

    for (xLodCounter = 0;
    xLodCounter < lNbLOD;
    xLodCounter ++)
    {
      p_stLocalVS->d_xThresholdsTable[xLodCounter] = 0.0;
      p_stLocalVS->d_p_stLodDefinitions[xLodCounter] = NULL;
    }

    return (p_stLocalVS);
}

void GLI_vGetVisualSetLOD(void *hVisualSet, long lNumberOfLodToGet,
                          MTH_tdxReal *p_xThreshold, struct GEO_tdstGeometricObject_ **h_stObject)
{
    GEO_tdstVisualSet *p_stVisualSet = (GEO_tdstVisualSet *)hVisualSet;

    if (lNumberOfLodToGet < (long)p_stVisualSet->xNbLodDefinitions)
    {
        *p_xThreshold = p_stVisualSet->d_xThresholdsTable[lNumberOfLodToGet];
        *h_stObject = p_stVisualSet->d_p_stLodDefinitions[lNumberOfLodToGet];
    }
}

struct GEO_tdstGeometricObject_ *__cdecl GLI_hGetVisualSetGeometricForADistance(GEO_tdstVisualSet *p_stVSE, MTH_tdxReal xThreshold)
{
    int i;
    int nKeys = (int)p_stVSE->xNbLodDefinitions;

    for (i = 0; i < nKeys - 1; i++) {
        if (p_stVSE->d_xThresholdsTable[i + 1] > xThreshold) {
            break;
        }
    }
    return p_stVSE->d_p_stLodDefinitions[i];
}

/* 0x0042af60 */
long GLI_lGetVisualSetNumbertOfLOD(GEO_tdxHandleToVisualSet hVisualSet)
{
    return (long)hVisualSet->xNbLodDefinitions;
}

/* 0x0042b2b0 */
ACP_tdxHandleToRadiosity GLI_hGetRLI ( GEO_tdxHandleToVisualSet hVisualSet, unsigned char ucIndex )
{
    if (ucIndex < hVisualSet->lNumberOfRLI)
        return hVisualSet->d_hRLI[ucIndex];
    return NULL;
}

#include "ISI/ISI_Ext.h"

/* 0x0042B2D0 */
ACP_tdxHandleToRadiosity GLI_hComputeBlendRLI (GEO_tdxHandleToVisualSet hVisualSet,
																							 unsigned char ucIndex1,
																							 unsigned char ucIndex2,
																							 void *xNumISILOD,
																							 MTH_tdxReal xPercent) {
	ACP_tdxHandleToRadiosity hRLI1, hRLI2 ;

	if ( ucIndex1 < hVisualSet->lNumberOfRLI && ucIndex2 < hVisualSet->lNumberOfRLI ) {
		hRLI1 = hVisualSet->d_hRLI[ucIndex1] ;
		hRLI2 = hVisualSet->d_hRLI[ucIndex2] ;

		return ISI_hComputeBlendRLI ( hRLI1, hRLI2, xNumISILOD, xPercent ) ;
	}
	return NULL ;
}
