#include "../game/system_calls.h"

/* The second ship comes on weekday 6, with the same points as the first one. */
int SysWork_IsSecondShipDue(int weekday) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->secondShipEnabled && system->shipPoints >= SHIP_POINTS_DUE && weekday == 6) {
        return 1;
    }
    return 0;
}
