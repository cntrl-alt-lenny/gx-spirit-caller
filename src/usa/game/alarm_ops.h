#ifndef GAME_ALARM_OPS_H_
#define GAME_ALARM_OPS_H_

#include "../game/alarm.h"

/* Create, initialise and cancel alarms and count timer ticks. */

extern void OS_CreateAlarm(Alarm *p);
extern void OS_InitAlarm(void);
extern void OS_InitVAlarm(void);
extern unsigned int OS_IsAlarmAvailable(void);
extern void OSi_ArrangeTimer(void);
extern void OSi_CountUpTick(void *unused);
extern void Os_CancelAlarm(Alarm *a);

extern unsigned short gOsAlarmAvailable;

#endif /* GAME_ALARM_OPS_H_ */
