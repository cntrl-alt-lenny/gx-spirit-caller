/* Pm_RemoveSleepCallback: thunk — `PMi_DeleteList(gPmSleepCallbackList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gPmSleepCallbackList
 *     bx ip
 */

struct PmCallback;
extern void PMi_DeleteList(struct PmCallback **head, struct PmCallback *node);
extern struct PmCallback *gPmSleepCallbackList;

void Pm_RemoveSleepCallback(struct PmCallback *arg) {
    PMi_DeleteList(&gPmSleepCallbackList, arg);
}
