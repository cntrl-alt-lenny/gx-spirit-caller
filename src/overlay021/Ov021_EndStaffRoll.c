#include "game/ov021_core.h"

/* Closes the script, hides the names and stops the sound. */
int Ov021_EndStaffRoll(StaffRoll *roll) {
    if (roll->script != 0) {
        func_020212cc(roll->script);
        roll->script = 0;
    }
    Ov021_ShowStaffRoll(roll, 0);
    func_02036590(SOUND_GROUP(4), 0);
    return 1;
}
