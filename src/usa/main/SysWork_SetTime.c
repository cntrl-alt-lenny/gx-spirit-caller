#include "../game/system_calls.h"

void SysWork_SetTime(u32 time) {
    SAVED_SYSTEM()->time = time;
}
