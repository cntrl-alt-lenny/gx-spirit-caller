#include "../game/system_work.h"

extern int SysWork_GetPartOfDay(void);

int MapPlace_GetOpenNow(void) {
    SavedSystem *system;
    int hidden;

    system = SAVED_SYSTEM();
    hidden = 0;
    if (SysWork_GetPartOfDay() != 2) {
        hidden = MapPlace_GetBit(12);
        hidden |= MapPlace_GetBit(8);
    }
    return system->openPlaces & ~hidden;
}
