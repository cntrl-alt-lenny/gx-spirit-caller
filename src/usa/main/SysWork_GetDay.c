#include "../game/system_calls.h"

u16 SysWork_GetDay(void) {
    return (u16)SAVED_SYSTEM()->calendar;
}
