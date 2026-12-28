#include "../game/power.h"
/* Pm_SetLed: StyleA dispatch -> r=helperA(.., cb, &out); if r return r;
 * tail PMi_WaitBusy(); return out. cb = PMi_DummyCallback. */
#include <nitro/pm.h>

extern void PMi_DummyCallback(int value, int *ptr);
extern int PMi_SetLEDAsync(int mode, PowerCallback callback, int *out);
int Pm_SetLed(int a0) {
    int out;
    int r = PMi_SetLEDAsync(a0, PMi_DummyCallback, &out);
    if (r != 0) return r;
    PMi_WaitBusy();
    return out;
}
