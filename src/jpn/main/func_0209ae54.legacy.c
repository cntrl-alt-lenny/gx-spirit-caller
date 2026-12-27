/* func_0209ae54: StyleA dispatch -> r=helperA(.., cb, &out); if r return r;
 * tail PMi_WaitBusy(); return out. cb = PMi_DummyCallback. */
#include <nitro/pm.h>

extern void PMi_DummyCallback(int value, int *ptr);
extern int PM_SetBackLightAsync(int screen, int state, void (*callback)(int result, int *out),
        int *out);
int func_0209ae54(int a0, int a1) {
    int out;
    int r = PM_SetBackLightAsync(a0, a1, PMi_DummyCallback, &out);
    if (r != 0) return r;
    PMi_WaitBusy();
    return out;
}
