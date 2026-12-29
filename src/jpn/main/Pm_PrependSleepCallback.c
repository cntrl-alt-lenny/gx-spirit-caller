/* Pm_PrependSleepCallback: thunk — `PMi_PrependList(gPmSleepCallbackList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gPmSleepCallbackList
 *     bx ip
 */

#include "../game/power.h"

struct PmCallback;
extern struct PmCallback *gPmSleepCallbackList;

void Pm_PrependSleepCallback(struct PmCallback *arg) {
    PMi_PrependList(&gPmSleepCallbackList, arg);
}
