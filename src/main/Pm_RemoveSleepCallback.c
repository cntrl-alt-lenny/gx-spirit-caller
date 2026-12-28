/* Pm_RemoveSleepCallback: thunk — `PMi_DeleteList(gPmSleepCallbackList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gPmSleepCallbackList
 *     bx ip
 */

struct node;
extern void PMi_DeleteList(struct node **head, struct node *node);
extern struct node *gPmSleepCallbackList;

void Pm_RemoveSleepCallback(struct node *arg) {
    PMi_DeleteList(&gPmSleepCallbackList, arg);
}
