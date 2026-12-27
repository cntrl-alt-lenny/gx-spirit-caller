#include "../game/system_calls.h"

int SysWork_GetTimeSlot(void) {
    return Time_GetSlot(SysWork_GetTime());
}
