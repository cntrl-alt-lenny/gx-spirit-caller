/* func_020952e4: thunk — `OS_LockMutex(data_021a6734)`. */

extern int OS_LockMutex(void *p);
extern char data_021a6734[];

int func_020952e4(void) {
    return OS_LockMutex(data_021a6734);
}
