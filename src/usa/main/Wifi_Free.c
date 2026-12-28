/* Wifi_Free: minimal pass-through thunk to Task_InvokeLocked. */

extern void Task_InvokeLocked(void *block);

void Wifi_Free(void *p) {
    Task_InvokeLocked(p);
}
