/* func_020951f0: thunk — `OS_LockMutex(data_021a6654)`. */

extern int OS_LockMutex(void *p);
extern char data_021a6654[];

int func_020951f0(void) {
    return OS_LockMutex(data_021a6654);
}
