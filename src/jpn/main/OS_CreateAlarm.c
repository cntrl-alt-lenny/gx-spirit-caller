#include "../game/alarm_ops.h"
#include "../game/alarm.h"

/* OS_CreateAlarm: clear two fields at offsets 0 and 8. */

void OS_CreateAlarm(Alarm *p) {
    p->handler = 0;
    p->tag = 0;
}
