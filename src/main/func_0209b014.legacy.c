/* func_0209b014: StyleA dispatch -> r=helperA(.., cb, &out); if r return r;
 * tail PMi_WaitBusy(); return out. cb = PMi_DummyCallback. */
#include <nitro/pm.h>

extern void PMi_DummyCallback(int value, int *ptr);
extern int PMi_SetLEDAsync(int mode, void (*callback)(int result, int *out), int *out);
int func_0209b014(int a0) {
    int out;
    int r = PMi_SetLEDAsync(a0, PMi_DummyCallback, &out);
    if (r != 0) return r;
    PMi_WaitBusy();
    return out;
}
