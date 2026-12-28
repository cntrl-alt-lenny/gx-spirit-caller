#include "../game/power.h"
#include <nitro/pm.h>

extern void PMi_DummyCallback(int value, int *ptr);
extern int PM_SetBackLightAsync(int screen, int state, PowerCallback callback, int *out);

/* Switches the light of screen 0, 1 or 2 (both, a guess) on (state 1) or off (0), and waits for
 * the answer. Returns 0 for success. */
int Pm_SetBacklight(int screen, int state) {
    int out;
    int error = PM_SetBackLightAsync(screen, state, PMi_DummyCallback, &out);

    if (error != 0) {
        return error;
    }
    PMi_WaitBusy();
    return out;
}
