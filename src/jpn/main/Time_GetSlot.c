#include "../game/system_calls.h"

int Time_GetSlot(int time) {
    return time >> 4;
}
