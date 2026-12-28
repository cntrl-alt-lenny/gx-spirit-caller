#include "../game/power.h"
#include <nitro/pm.h>

extern void PMi_DummyCallback(int value, int *ptr);
extern int PMi_SendLEDPatternCommandAsync(int pattern, PowerCallback callback, int *out);

int PMi_SendLEDPatternCommand(int pattern) {
    int out;
    int r = PMi_SendLEDPatternCommandAsync(pattern, PMi_DummyCallback, &out);

    if (r != 0) {
        return r;
    }
    PMi_WaitBusy();
    return out;
}
