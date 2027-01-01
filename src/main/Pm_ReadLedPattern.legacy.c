/* Reads the pattern of the power light and waits for the answer. 0 or an error number. */
#include "game/power.h"
#include <nitro/pm.h>

int Pm_ReadLedPattern(int *value) {
    int out;
    int r = PM_GetLEDPatternAsync(value, PMi_DummyCallback, &out);
    if (r != 0) {
        return r;
    }
    PMi_WaitBusy();
    return out;
}
