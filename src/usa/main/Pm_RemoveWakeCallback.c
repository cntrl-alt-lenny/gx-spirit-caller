/* Pm_RemoveWakeCallback: thunk — `PMi_DeleteList(gPmWakeCallbackList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gPmWakeCallbackList
 *     bx ip
 */

#include "../game/power.h"

struct PmCallback;
extern struct PmCallback *gPmWakeCallbackList;

void Pm_RemoveWakeCallback(struct PmCallback *arg) {
    PMi_DeleteList(&gPmWakeCallbackList, arg);
}
