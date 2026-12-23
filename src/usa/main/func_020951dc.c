/* func_020951dc: thunk — `OS_UnlockMutex(data_021a6654)`. */

extern int OS_UnlockMutex(void *p);
extern char data_021a6654[];

int func_020951dc(void) {
    return OS_UnlockMutex(data_021a6654);
}
