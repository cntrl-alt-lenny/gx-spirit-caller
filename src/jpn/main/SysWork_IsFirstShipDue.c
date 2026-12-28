#include "../game/system_calls.h"

/* The first ship comes on weekday 0, with enough points. It does not need the second ship. */
int SysWork_IsFirstShipDue(int weekday) {
    SavedSystem *system = SAVED_SYSTEM();

    if (weekday == 0 && system->shipPoints >= SHIP_POINTS_DUE) {
        return 1;
    }
    return 0;
}
