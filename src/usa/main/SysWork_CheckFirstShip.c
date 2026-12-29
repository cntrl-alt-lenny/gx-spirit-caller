#include "../game/system_calls.h"

/* Is the first ship here today? The first time, a mail tells the player. */
int SysWork_CheckFirstShip(void) {
    SavedSystem *system = SAVED_SYSTEM();
    int present;

    present = SysWork_IsFirstShipDue(SysWork_GetWeekday());
    if (present != 0) {
        if (system->firstShipMailSent == 0) {
            system->firstShipMailSent = 1;
            Mail_SendSpecial(4);
        }
    }
    return present;
}
