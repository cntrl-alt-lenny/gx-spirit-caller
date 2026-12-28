/* Os_LockWord: thunk — `Os_WaitForWordLock` with r3 = mov #0x0. */

extern int Os_WaitForWordLock(int a, int b, int c, int d);

int Os_LockWord(int a, int b, int c) {
    return Os_WaitForWordLock(a, b, c, 0x0);
}
