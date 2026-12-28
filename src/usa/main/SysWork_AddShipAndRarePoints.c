#include "../game/system_calls.h"

/* Adds the result of scene mode 44 to two counters that stop at 255. A result of 10 or more
 * gives all the points that a ship needs; it still comes only on its weekday. */
void SysWork_AddShipAndRarePoints(int result) {
    SavedSystem *system = SAVED_SYSTEM();
    u32 points;

    points = system->rareDuelistPoints + result;
    if (points > 255) {
        system->rareDuelistPoints = 255;
    } else {
        system->rareDuelistPoints = points;
    }

    if (result >= 10) {
        result = SHIP_POINTS_DUE;
    }
    points = system->shipPoints + result;
    if (points > 255) {
        system->shipPoints = 255;
    } else {
        system->shipPoints = points;
    }
}
