#include "../game/system_calls.h"

void SysWork_SetTimeSlot(int slot) {
    SysWork_GetTimeSlot();
    SysWork_SetTime(slot << 4);
}
