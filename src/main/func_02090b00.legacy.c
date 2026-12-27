typedef void (*Callback_020909d0)(void);
extern int OSi_DoTryLockByWord(unsigned int lockId, void *lock, Callback_020909d0 callback, int);
extern void WaitByLoop(int count);
int func_02090b00(int a, int b, int c, int d) {
    int result = OSi_DoTryLockByWord(a, (void *)b, (Callback_020909d0)c, d);
    if (result <= 0) return result;
    do {
        WaitByLoop(0x400);
        result = OSi_DoTryLockByWord(a, (void *)b, (Callback_020909d0)c, d);
    } while (result > 0);
    return result;
}
