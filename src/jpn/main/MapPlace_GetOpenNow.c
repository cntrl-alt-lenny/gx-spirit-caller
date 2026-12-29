#include "../game/system_calls.h"
#include "../game/system_work.h"

int MapPlace_GetOpenNow(void) {
    SavedSystem *system;
    int hidden;

    system = SAVED_SYSTEM();
    hidden = 0;
    if (SysWork_GetPartOfDay() != 2) {
        hidden = MapPlace_GetBitForPlace(12);
        hidden |= MapPlace_GetBitForPlace(8);
    }
    return system->openPlaces & ~hidden;
}
