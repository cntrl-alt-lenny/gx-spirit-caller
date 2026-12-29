#include "../game/story_events.h"
#include "../game/system_calls.h"

/* Record meeting duelist 4 at the lighthouse in chapter 2 or earlier. */
void Story_SetEarlyLighthouseDuelist4Flag(void) {
    SavedSystem *system = SAVED_SYSTEM();

    if ((u32)system->chapter > 2) {
        return;
    }
    if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_LIGHT_HOUSE)) {
        return;
    }
    if (SysWork_GetDuelist() != 4) {
        return;
    }
    system->metDuelist4AtLighthouseEarly = 1;
}
