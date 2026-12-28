struct OSLockWord;
extern int OSi_DoTryLockByWord(unsigned int lockId, struct OSLockWord *lock,
                               void (*callback)(void), int disableFiq);
extern void WaitByLoop(int count);
int Os_WaitForWordLock(int a, int b, int c, int d) {
    int result = OSi_DoTryLockByWord(a, (struct OSLockWord *)b, (void (*)(void))c, d);
    if (result <= 0) return result;
    do {
        WaitByLoop(0x400);
        result = OSi_DoTryLockByWord(a, (struct OSLockWord *)b, (void (*)(void))c, d);
    } while (result > 0);
    return result;
}
