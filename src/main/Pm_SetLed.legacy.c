#include "game/power.h"
#include <nitro/pm.h>

/* Sets the power light and waits until it is done. 0 or an error number. */
int Pm_SetLed(int mode) {
    int out;
    int result = PMi_SetLEDAsync(mode, PMi_DummyCallback, &out);
    if (result != 0) {
        return result;
    }
    PMi_WaitBusy();
    return out;
}
