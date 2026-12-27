#include "../game/system_calls.h"

int Time_GetSlotBit(int time) {
    return 1 << Time_GetSlot(time);
}
