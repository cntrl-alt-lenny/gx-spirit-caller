/* Pm_AppendWakeCallback: thunk — `PMi_AppendList(gPmWakeCallbackList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gPmWakeCallbackList
 *     bx ip
 */

struct PmCallback;
extern void PMi_AppendList(struct PmCallback **head,
        struct PmCallback *new_node);
extern struct PmCallback *gPmWakeCallbackList;

void Pm_AppendWakeCallback(struct PmCallback *arg) {
    PMi_AppendList(&gPmWakeCallbackList, arg);
}
