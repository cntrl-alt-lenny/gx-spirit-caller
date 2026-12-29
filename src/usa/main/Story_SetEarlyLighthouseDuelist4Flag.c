#include "../game/story_events.h"
#include "../game/system_calls.h"

/* Up to chapter 2, sets a bit when duelist 4 is met at the light house. What the bit means is not
 * known. */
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
    system->unk8f8_8 = 1;
}
