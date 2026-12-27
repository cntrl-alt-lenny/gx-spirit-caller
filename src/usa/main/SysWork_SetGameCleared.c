#include "../game/system_calls.h"

void SysWork_SetGameCleared(u32 cleared) {
    SAVED_SYSTEM()->gameCleared = cleared;
}
