/* func_0209a92c: StyleA dispatch -> r=helperA(.., cb, &out); if r return r;
 * tail PMi_WaitBusy(); return out. cb = PMi_DummyCallback. */
#include <nitro/pm.h>

extern void PMi_DummyCallback(int value, int *ptr);
extern int PM_GetLEDPatternAsync(int *pattern, void (*callback)(int result, int *out), int *out);
int func_0209a92c(int *value) {
    int out;
    int r = PM_GetLEDPatternAsync(value, PMi_DummyCallback, &out);
    if (r != 0) return r;
    PMi_WaitBusy();
    return out;
}
