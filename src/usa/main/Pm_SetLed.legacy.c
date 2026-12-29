#include "../game/power.h"
/* Pm_SetLed: StyleA dispatch -> r=helperA(.., cb, &out); if r return r;
 * tail PMi_WaitBusy(); return out. cb = PMi_DummyCallback. */
#include <nitro/pm.h>

int Pm_SetLed(int mode) {
    int out;
    int result = PMi_SetLEDAsync(mode, PMi_DummyCallback, &out);
    if (result != 0) {
        return result;
    }
    PMi_WaitBusy();
    return out;
}
