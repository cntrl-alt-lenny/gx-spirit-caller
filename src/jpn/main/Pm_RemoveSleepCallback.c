/* PMi_DeleteList(&gPmSleepCallbackList, arg) */

#include "../game/power_state.h"
#include "../game/power.h"

struct PmCallback;

void Pm_RemoveSleepCallback(struct PmCallback *arg) {
    PMi_DeleteList(&gPmSleepCallbackList, arg);
}
