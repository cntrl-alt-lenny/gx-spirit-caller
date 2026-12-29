/* Advance the day and reset the clock. */

#include "../game/system_calls.h"

void SysWork_StartDayAtTimeZero(void) {
    SysWork_GetTime();
    SysWork_StartNewDay();
    SysWork_SetTime(0);
}
