#include "../game/system_calls.h"

u32 SysWork_IsGameCleared(void) {
    return SAVED_SYSTEM()->gameCleared;
}
