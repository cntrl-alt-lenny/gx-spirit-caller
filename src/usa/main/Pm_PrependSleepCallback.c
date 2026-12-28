/* Pm_PrependSleepCallback: thunk — `PMi_PrependList(gPmSleepCallbackList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gPmSleepCallbackList
 *     bx ip
 */

struct PmCallback;
extern void PMi_PrependList(struct PmCallback **head,
        struct PmCallback *new_node);
extern struct PmCallback *gPmSleepCallbackList;

void Pm_PrependSleepCallback(struct PmCallback *arg) {
    PMi_PrependList(&gPmSleepCallbackList, arg);
}
