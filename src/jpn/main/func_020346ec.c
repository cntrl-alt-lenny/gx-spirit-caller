/* func_020346ec: if `Wifi_GetLinkTask()` returns non-null, sets *result->f_30 = 1.
 *
 *     bl Wifi_GetLinkTask
 *     cmp r0, #0
 *     movne r1, #1
 *     strne r1, [r0, #0x30]
 */

extern void *Wifi_GetLinkTask(void);
void func_020346ec(void) {
    void *p = Wifi_GetLinkTask();
    if (p != 0) {
        *(int *)((char *)p + 0x30) = 1;
    }
}
