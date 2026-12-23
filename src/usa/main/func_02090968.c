/* func_02090968: thunk — `OSi_DoUnlockByWord` with r3 = mov #0x0. */

extern int OSi_DoUnlockByWord(int a, int b, int c, int d);

int func_02090968(int a, int b, int c, int _unused) {
    return OSi_DoUnlockByWord(a, b, c, 0x0);
}
