#ifndef RAYMAN2_GAM_PLAYANIM_INTERPOL_A3X_GLOB_H
#define RAYMAN2_GAM_PLAYANIM_INTERPOL_A3X_GLOB_H

#include "GAM/PlayAnim/Interpol/Specif/a3x_pref.h"

#define	SEB_Invalid	0xFFFF

#define xZero		MTH_C_ZERO
#define xOne		MTH_C_ONE

#define	xTwoPi		((SEB_xReal) 6.28318530718)

#define	xExpandValue	((SEB_xReal)3.05185094759971922971282082583e-5)

#define	lOneSubEps	32766

#define	lNbSin		8192L
#define	lNbSinDiv2	(lNbSin >> 1)
#define	lNbSinDiv4	(lNbSin >> 2)
#define	lNbSin34	(lNbSinDiv4 * 3)
#define	lMaskNbSin	(lNbSin - 1)

#define	SEB_xMaskQuatOri		0x0001
#define	SEB_xMaskQuatSca		0x0002
#define	SEB_xMaskScaleValues	0x0004
#define	SEB_xMaskPosition		0x0008
#define	SEB_xMaskAllLow			0x000F
#define	SEB_xMaskIdQuatOri		0x0010
#define	SEB_xMaskIdQuatSca		0x0020
#define	SEB_xMaskIdScaleValues	0x0040
#define	SEB_xMaskLastKey		0x0080
#define	SEB_xMaskZeroAngCentre	0x0100

#define	SEB_xTypeWrapLastKey		0x0200
#define	SEB_xTypeChangeOfHierarchy	0x0400
#define	SEB_xTypeHierarchized	0x0800
#define	SEB_xTypeSoundEvent		0x1000

typedef SEB_xReal		tdxMatrix33[3][3];
typedef SEB_xReal		tdxVector3[3];
typedef SEB_xReal		tdxQuater4[4];
typedef unsigned long	tdxULongVector3[3];
typedef signed short	tdxSShortQuater4[4];

typedef struct	tdstStackInfos_ {
	unsigned long	ulPosAlloc;
	unsigned long	ulStackPos;
	unsigned long	ulMaxPos;
	unsigned long	ulResetPos;
}	tdstStackInfos;

typedef struct	tdstNTTO_ {
#if !defined(U64) && !defined(NITRO)
	unsigned short	uwTypeOfObject;
	unsigned short	ucNumberInTable;
	unsigned char	ucTransparency;
#else
	unsigned short	uwTypeOfObject;
	unsigned char	ucNumberInTable;
	unsigned char	ucTransparency;
#endif
}	tdstNTTO;

typedef struct tdstHierarchy_ {
	unsigned short	uwChild;
	unsigned short	uwFather;
}	tdstHierarchy;

typedef struct	tdstOnlyFrame_ {
	unsigned short	uwNumOfAngularSpeedQuat;
	unsigned short	uwNumOfSpeedVector;

	unsigned short	uwHierarchyNbCouples;
	unsigned short	uwNumOfFirstHierarchyCouple;

	unsigned short	uwNumOfSavedFrame;

}	tdstOnlyFrame;

typedef struct	tdstChannel_ {
	unsigned short	uwNumberOfKeys;
	unsigned short	uwChannelNumber;
	unsigned short	uwNumOfLocalPivotPos;

	unsigned short	uwNumOfFirstFrame;
	unsigned long	ulNumOfFirstFrameKF;
	unsigned short	uwNumOfFirstKeyFrame;
	unsigned short	uwAlign;
}	tdstChannel;

typedef struct	tdstFrameKF_ {
	unsigned long	ulNumOfKeyFrame;
}	tdstFrameKF;

typedef struct	tdstFrame_ {

	unsigned short	uwNumOfNTTO;

}	tdstFrame;

/* 0x00419BD0 */
typedef struct	tdstKeyFrame_ {
	tdxVector3		a3_xWorldPivotPosition;
	SEB_xReal		xDistMaster;

	unsigned short	uwFrameNumber;
	unsigned short	uwMask;

	unsigned short	uwNumOfQuatOri;
	unsigned short	uwNumOfQuatSca;
	unsigned short	uwNumOfScaleValues;
	unsigned short	uwNumOfPosition;

	unsigned short	uwAngQuatOri;
	unsigned short	uwAngQuatSca;
	unsigned short	uwAngObjCentre;
	signed short	swInterpolationParameter;
}	tdstKeyFrame;

typedef struct	tdstA3dGENERAL_ {
	unsigned short	uwAnimationSpeed;

	unsigned short	uwNumberOfVectors;
	unsigned short	uwNumberOfQuaternions;
	unsigned short	uwNumberOfHierarchies;
	unsigned short	uwNumberOfNTTO;
	unsigned short	uwNumberOfSavedFrames;

	unsigned short	uwNumberOfChannels;
	unsigned short	uwNumberOfFrames;
	unsigned short	uwNumberOfKeyFrames;
	unsigned short	uwPCAlign;
	unsigned short	uwNumberOfEvents;
	unsigned short	uwNumOfFirstPosition;

	unsigned short	uwStartFrame;
	unsigned short	uwEndFrame;
	unsigned short	uwFakeAnimSpeed;
	unsigned short	uwFlags;

	unsigned short	uwNumOfAnimationTranslationOffset;
	unsigned short	uwNumOfAnimationRotationOffset;

	unsigned short	uwNumberOfMorphData;

	unsigned short	uwNumOfFirstVector;
	unsigned short	uwNumOfFirstQuaternion;
	unsigned short	uwNumOfFirstHierarchy;
	unsigned short	uwNumOfFirstNTTO;

	unsigned short	uwNumOfFirstOnlyFrame;
	unsigned short	uwNumOfFirstChannel;
	unsigned short	uwNumOfFirstEvent;
	unsigned short	uwNumOfFirstMorphData;

	unsigned short	uwAlign;
}	tdstA3dGENERAL;

#endif
