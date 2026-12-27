#include "../game/system_calls.h"

int SysWork_IsMondayToThursday(void) {
    if (SysWork_IsWeekday() != 0) {
        if (SysWork_GetWeekday() != 5) {
            return 1;
        }
    }
    return 0;
}
