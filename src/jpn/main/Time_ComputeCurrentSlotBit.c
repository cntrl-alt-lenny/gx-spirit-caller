#include "../game/system_calls.h"

void Time_ComputeCurrentSlotBit(void) {
    Time_GetSlotBit(SysWork_GetTime());
}
