#ifndef __U_TIMER_H__
#define __U_TIMER_H__

#define  fn_wTimerReleaseEvents()

void            fn_vTimerGetCounter( short, void *);
unsigned long   fn_ulTimerTickPerSecond(short);

unsigned long fn_ulTimerEventTickPerSecond(short);

#endif
