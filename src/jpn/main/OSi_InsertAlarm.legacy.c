#include <nitro/os_time.h>

typedef unsigned long long u64;
typedef long long s64;
#include "../game/alarm.h"
extern u64 _ll_udiv(u64, u64);
extern void OSi_SetTimer(Alarm *alarm);

void OSi_InsertAlarm(Alarm *alarm, u64 time) {
    Alarm *p;

    if (alarm->period != 0) {
        u64 now = OS_GetTick();

        time = alarm->start;
        if (time < now) {
            u64 period = alarm->period;

            time += period * (_ll_udiv(now - time, period) + 1);
        }
    }
    alarm->time = time;
    for (p = gOSi_AlarmQueue.head; p; p = p->next) {
        if ((s64)(time - p->time) < 0) {
            alarm->prev = p->prev;
            p->prev = alarm;
            alarm->next = p;
            if (alarm->prev) {
                alarm->prev->next = alarm;
                return;
            }
            gOSi_AlarmQueue.head = alarm;
            OSi_SetTimer(alarm);
            return;
        }
    }
    alarm->next = 0;
    p = gOSi_AlarmQueue.tail;
    gOSi_AlarmQueue.tail = alarm;
    alarm->prev = p;
    if (p) {
        p->next = alarm;
        return;
    }
    gOSi_AlarmQueue.tail = alarm;
    gOSi_AlarmQueue.head = alarm;
    OSi_SetTimer(alarm);
}
