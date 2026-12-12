#ifndef A3X_PREF_H
#define A3X_PREF_H

#if defined(NITRO)
#define	SEB_xReal	signed long
#elif defined(U64)
#ifdef A3X_BINARISATION
#define	SEB_xReal	double
#else
#define	SEB_xReal	float
#endif
#else
#define	SEB_xReal	float
#endif

#endif
