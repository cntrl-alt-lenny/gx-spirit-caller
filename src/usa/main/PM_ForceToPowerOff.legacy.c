#include "../game/power.h"

#include <nitro/pm.h>

extern void PMi_DummyCallback(int value, int *ptr);
extern int PM_ForceToPowerOffAsync(PowerCallback callback, int *out);

int PM_ForceToPowerOff(void) {
    int out;
    int r = PM_ForceToPowerOffAsync(PMi_DummyCallback, &out);

    if (r != 0) {
        return r;
    }
    PMi_WaitBusy();
    return out;
}
