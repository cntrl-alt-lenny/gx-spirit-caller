#include "../game/deck.h"
#include "../game/system_calls.h"

u32 Save_IsGameCleared(void) {
    return SysWork_IsGameCleared();
}
