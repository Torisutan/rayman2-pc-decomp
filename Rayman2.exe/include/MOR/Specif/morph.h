#ifndef MOR_SPECIF_MORPH_H
#define MOR_SPECIF_MORPH_H

#include "PO/POHandl.h"

typedef struct MOR_stMorphStruct_
{
	ACP_tdxBool	bInUse;
	HIE_tdxHandleToSuperObject hActorSuperObject;
	ACP_tdxIndex               xStartIndexInObjectTable;
	ACP_tdxIndex               xEndIndexInObjectTable;
    unsigned char              ucMorphType;
	int                        iNbMillisecond;
	int                        iStart;
	int                        iEnd;
	int                        iStep;
	int                        iCurrent;
	unsigned short             xChannelIndex;             /* 0x00443890 */
	PO_tdxHandleToPhysicalObject hOriginalPhysicalObject;
	PO_tdxHandleToPhysicalObject p_stMorphPO;
} MOR_tdstMorphStruct;

#endif
