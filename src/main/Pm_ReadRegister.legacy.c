/* Reads a register of the power chip and waits for the answer. 0 or an error number. */
#include "game/power.h"
#include <nitro/pm.h>

int Pm_ReadRegister(int index, unsigned short *value) {
    int out;
    int r = PMi_ReadRegisterAsync(index, value, PMi_DummyCallback, &out);
    if (r != 0) {
        return r;
    }
    PMi_WaitBusy();
    return out;
}
