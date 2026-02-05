#ifndef __TIMER_H
#define __TIMER_H

#include <exec/types.h>

BOOL TimerOpen(VOID);
VOID TimerClose(VOID);
LONG TimerSignal(VOID);
VOID TimerSend(VOID);

#endif
