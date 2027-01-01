#include "game/system_calls.h"
#include "game/system_work.h"

/* The open places of the map. The haunted dorm and the old castle are open only at night. */
int MapPlace_GetOpenNow(void) {
    SavedSystem *system;
    int hidden;

    system = SAVED_SYSTEM();
    hidden = 0;
    if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
        hidden = MapPlace_GetBitForPlace(MAP_HAUNTED_DORM);
        hidden |= MapPlace_GetBitForPlace(MAP_OLD_CASTLE);
    }
    return system->openPlaces & ~hidden;
}
