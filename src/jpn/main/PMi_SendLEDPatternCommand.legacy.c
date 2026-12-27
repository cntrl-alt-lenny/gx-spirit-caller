#include <nitro/pm.h>

extern void PMi_DummyCallback(int value, int *ptr);
extern int PMi_SendLEDPatternCommandAsync(int a0, void (*cb)(int result, int *out), int *out);

int PMi_SendLEDPatternCommand(int pattern) {
    int out;
    int r = PMi_SendLEDPatternCommandAsync(pattern, PMi_DummyCallback, &out);

    if (r != 0) {
        return r;
    }
    PMi_WaitBusy();
    return out;
}
