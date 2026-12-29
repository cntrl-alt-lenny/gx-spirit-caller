/* PMi_DeleteList(&gPmWakeCallbackList, arg) */

#include "../game/power_state.h"
#include "../game/power.h"

struct PmCallback;

void Pm_RemoveWakeCallback(struct PmCallback *arg) {
    PMi_DeleteList(&gPmWakeCallbackList, arg);
}
