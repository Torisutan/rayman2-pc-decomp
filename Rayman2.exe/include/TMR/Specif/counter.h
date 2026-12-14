#ifndef _TIMER_SPECIF_H
#define _TIMER_SPECIF_H

#pragma warning(disable:4035)
static __inline unsigned long TMR_fn_ulFastGetInternalCounter(void)
{
	__asm
	{
		push edx
		_emit 0x0F
		_emit 0x31
		pop edx
	}
}
#pragma warning(default:4035)

#endif
