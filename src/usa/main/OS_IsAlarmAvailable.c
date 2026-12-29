/* OS_IsAlarmAvailable: read u16 at gOsAlarmAvailable+0x0. */

#include "../game/alarm_ops.h"

extern char gOsAlarmAvailable[];

unsigned int OS_IsAlarmAvailable(void) {
    return *(unsigned short *)gOsAlarmAvailable;
}
