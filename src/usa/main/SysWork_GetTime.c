#include "../game/system_calls.h"

u32 SysWork_GetTime(void) {
    return SAVED_SYSTEM()->time;
}
