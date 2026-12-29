/* Send the special mail only on the first successful weekday check. */
#include "../game/system_calls.h"
#include "../game/system_work.h"

int SysWork_CheckSecondShip(void) {
    SavedSystem *work = GetSystemWork();
    int present;

    present = SysWork_IsSecondShipDue(SysWork_GetWeekday());
    if (present != 0) {
        if (work->secondShipMailSent == 0) {
            work->secondShipMailSent = 1;
            Mail_SendSpecial(5);
        }
    }
    return present;
}
