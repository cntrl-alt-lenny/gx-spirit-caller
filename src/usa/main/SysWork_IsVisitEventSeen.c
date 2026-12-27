#include "../game/system_calls.h"

u32 SysWork_IsVisitEventSeen(void) {
    return SAVED_SYSTEM()->visitEventSeen;
}
