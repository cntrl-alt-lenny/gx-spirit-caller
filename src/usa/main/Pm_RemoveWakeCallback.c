/* Pm_RemoveWakeCallback: thunk — `PMi_DeleteList(gPmWakeCallbackList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gPmWakeCallbackList
 *     bx ip
 */

struct node;
extern void PMi_DeleteList(struct node **head, struct node *node);
extern struct node *gPmWakeCallbackList;

void Pm_RemoveWakeCallback(struct node *arg) {
    PMi_DeleteList(&gPmWakeCallbackList, arg);
}
