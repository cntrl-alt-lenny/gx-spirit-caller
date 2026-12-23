/* PMi_SendLEDPatternCommand: StyleA dispatch -> r=helperA(.., cb, &out); if r return r;
 * tail PMi_WaitBusy(); return out. cb = PMi_DummyCallback. */
#include <nitro/pm.h>

extern void PMi_DummyCallback(int value, int *ptr);
extern int PMi_SendLEDPatternCommandAsync(int a0, void (*cb)(int result, int *out), int *out);
int PMi_SendLEDPatternCommand(int a0) {
    int out;
    int r = PMi_SendLEDPatternCommandAsync(a0, PMi_DummyCallback, &out);
    if (r != 0) return r;
    PMi_WaitBusy();
    return out;
}
