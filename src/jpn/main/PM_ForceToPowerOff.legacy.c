/* PM_ForceToPowerOff: StyleA dispatch -> r=helperA(.., cb, &out); if r return r;
 * tail PMi_WaitBusy(); return out. cb = PMi_DummyCallback. */
#include <nitro/pm.h>

extern void PMi_DummyCallback(int value, int *ptr);
extern int PM_ForceToPowerOffAsync(void (*cb)(int result, int *out), int *out);
int PM_ForceToPowerOff(void) {
    int out;
    int r = PM_ForceToPowerOffAsync(PMi_DummyCallback, &out);
    if (r != 0) return r;
    PMi_WaitBusy();
    return out;
}
