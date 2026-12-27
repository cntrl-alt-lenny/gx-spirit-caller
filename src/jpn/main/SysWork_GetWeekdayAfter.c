#include "../game/system_calls.h"

int SysWork_GetWeekdayAfter(int days) {
    int day = days + SysWork_GetDay();

    return day % 7;
}
