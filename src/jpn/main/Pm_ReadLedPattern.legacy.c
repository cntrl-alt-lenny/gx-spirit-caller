/* Pm_ReadLedPattern: StyleA dispatch -> r=helperA(.., cb, &out); if r return r;
 * tail PMi_WaitBusy(); return out. cb = PMi_DummyCallback. */
#include "../game/power.h"
#include <nitro/pm.h>

extern void PMi_DummyCallback(int value, int *ptr);
extern int PM_GetLEDPatternAsync(int *pattern, PowerCallback callback, int *out);
int Pm_ReadLedPattern(int *value) {
    int out;
    int r = PM_GetLEDPatternAsync(value, PMi_DummyCallback, &out);
    if (r != 0) return r;
    PMi_WaitBusy();
    return out;
}
