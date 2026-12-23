/* func_020952d0: thunk — `OS_UnlockMutex(data_021a6734)`. */

extern int OS_UnlockMutex(void *p);
extern char data_021a6734[];

int func_020952d0(void) {
    return OS_UnlockMutex(data_021a6734);
}
