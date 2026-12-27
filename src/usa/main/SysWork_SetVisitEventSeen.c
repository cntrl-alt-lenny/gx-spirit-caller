#include "../game/system_calls.h"

void SysWork_SetVisitEventSeen(u32 seen) {
    SAVED_SYSTEM()->visitEventSeen = seen;
}
