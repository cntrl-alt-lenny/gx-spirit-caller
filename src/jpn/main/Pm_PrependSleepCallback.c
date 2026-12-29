/* PMi_PrependList(&gPmSleepCallbackList, arg) */

#include "../game/power_state.h"
#include "../game/power.h"

struct PmCallback;

void Pm_PrependSleepCallback(struct PmCallback *arg) {
    PMi_PrependList(&gPmSleepCallbackList, arg);
}
