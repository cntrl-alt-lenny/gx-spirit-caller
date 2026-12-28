/* Pm_AppendWakeCallback: thunk — `PMi_AppendList(gPmWakeCallbackList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gPmWakeCallbackList
 *     bx ip
 */

struct SndSleepCallback;
extern void PMi_AppendList(struct SndSleepCallback **head,
        struct SndSleepCallback *new_node);
extern struct SndSleepCallback *gPmWakeCallbackList;

void Pm_AppendWakeCallback(struct SndSleepCallback *arg) {
    PMi_AppendList(&gPmWakeCallbackList, arg);
}
