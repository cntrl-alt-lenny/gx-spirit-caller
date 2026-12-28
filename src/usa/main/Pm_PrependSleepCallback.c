/* Pm_PrependSleepCallback: thunk — `PMi_PrependList(gPmSleepCallbackList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gPmSleepCallbackList
 *     bx ip
 */

struct SndSleepCallback;
extern void PMi_PrependList(struct SndSleepCallback **head,
        struct SndSleepCallback *new_node);
extern struct SndSleepCallback *gPmSleepCallbackList;

void Pm_PrependSleepCallback(struct SndSleepCallback *arg) {
    PMi_PrependList(&gPmSleepCallbackList, arg);
}
