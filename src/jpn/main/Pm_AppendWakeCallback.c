/* Pm_AppendWakeCallback: thunk — `PMi_AppendList(gPmWakeCallbackList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gPmWakeCallbackList
 *     bx ip
 */

#include "../game/power.h"

struct PmCallback;
extern struct PmCallback *gPmWakeCallbackList;

void Pm_AppendWakeCallback(struct PmCallback *arg) {
    PMi_AppendList(&gPmWakeCallbackList, arg);
}
