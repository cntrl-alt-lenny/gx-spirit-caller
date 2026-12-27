/* func_020343e0: side-effect call + global zero. Calls
 * Wifi_GetLinkTask() (return discarded) then sets data_0219b1fc = 0.
 */

extern void *Wifi_GetLinkTask(void);
extern void *data_0219b1fc;

void func_020343e0(void) {
    Wifi_GetLinkTask();
    data_0219b1fc = 0;
}
