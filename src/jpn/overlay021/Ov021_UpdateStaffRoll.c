#include "../game/ov021_core.h"

enum { ROLL_WAIT, ROLL_SCROLL, ROLL_OVER };

/* Waits three frames, then scrolls until the script has closed itself. */
int Ov021_UpdateStaffRoll(StaffRoll *roll) {
    switch (roll->state) {
    case ROLL_WAIT:
        if (roll->timer == 3) {
            Ov021_OpenStaffRoll(roll);
            roll->state = ROLL_SCROLL;
            roll->timer = 0;
        }
        break;
    case ROLL_SCROLL:
        Ov021_ScrollStaffRoll(roll);
        if (Script_IsOpen(roll->script) == 0) {
            roll->script = 0;
            roll->state = ROLL_OVER;
            roll->timer = 0;
        }
        break;
    case ROLL_OVER:
        return 1;
    }
    roll->timer += 1;
    return 0;
}
