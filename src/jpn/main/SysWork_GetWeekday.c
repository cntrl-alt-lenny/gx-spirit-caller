#include "../game/system_calls.h"

int SysWork_GetWeekday(void) {
    return SysWork_GetWeekdayAfter(0);
}
