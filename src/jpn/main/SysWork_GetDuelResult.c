#include "../game/system_calls.h"

u32 SysWork_GetDuelResult(void) {
    return SAVED_SYSTEM()->duelResult;
}
