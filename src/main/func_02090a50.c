/* func_02090a50: thunk — `OSi_DoUnlockByWord` with r3 = mov #0x0. */

extern int OSi_DoUnlockByWord(int lockId, int lock, int callback, int d);

int func_02090a50(int a, int b, int c) {
    return OSi_DoUnlockByWord(a, b, c, 0x0);
}
