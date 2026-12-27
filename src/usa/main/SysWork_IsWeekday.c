#include "../game/system_calls.h"

int SysWork_IsWeekday(void) {
    return Weekday_IsMondayToFriday(SysWork_GetWeekday());
}
