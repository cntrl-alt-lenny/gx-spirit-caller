/* Pm_RemoveWakeCallback: thunk — `PMi_DeleteList(gPmWakeCallbackList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gPmWakeCallbackList
 *     bx ip
 */

struct PmCallback;
extern void PMi_DeleteList(struct PmCallback **head, struct PmCallback *node);
extern struct PmCallback *gPmWakeCallbackList;

void Pm_RemoveWakeCallback(struct PmCallback *arg) {
    PMi_DeleteList(&gPmWakeCallbackList, arg);
}
