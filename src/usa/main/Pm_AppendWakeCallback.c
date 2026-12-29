/* PMi_AppendList(&gPmWakeCallbackList, arg) */

#include "../game/power_state.h"
#include "../game/power.h"

struct PmCallback;

void Pm_AppendWakeCallback(struct PmCallback *arg) {
    PMi_AppendList(&gPmWakeCallbackList, arg);
}
