#ifndef __GMTPROTO_H__
#define __GMTPROTO_H__

#include "ACP/ACP_types.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"

#ifdef  __cplusplus
extern "C" {
#endif

typedef	struct GMT_tdstCollideMaterial_
{
	short			wTypeOfZone;
	GMT_tdxMask		xIdentifier;
} GMT_tdstCollideMaterial;

typedef struct GMT_tdstGameMaterial_
{
	ACP_tdxHandleOfMaterial					hVisualMaterial ;
	DNM_tdxHandleToMecMatCharacteristics	hMechanicsMaterial ;
	SND_tdxHandleToSoundMaterial			hSoundMaterial;
	GMT_tdxHandleToCollideMaterial			hCollideMaterial ;

#ifdef SECTOR_IN_GMT
	HIE_tdxHandleToSuperObject				hSectorMaterial ;
#endif
} GMT_tdstGameMaterial ;

#define GMT_C_InvalidSoundMaterial ((SND_tdxHandleToSoundMaterial)(-1))
#define GMT_C_InvalidCollideMaterial ((GMT_tdxHandleToCollideMaterial)(-1))
#define GMT_C_ulInvalidHandle (GMT_tdxHandleToGameMaterial)(0xcdcdcdcd)

#define	GMT_C_wZDM (short)0
#define GMT_C_wZDR (short)1
#define GMT_C_wZDE (short)2
#define GMT_C_wZDD (short)3

#ifdef  __cplusplus
}
#endif

#endif
