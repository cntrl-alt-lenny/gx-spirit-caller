extern int OSi_DoUnlockByWord(int lockId, int lock, void *callback, int a3);
extern void OSi_FreeCartridgeBus(void);

int func_020909b0(int a0) {
    return OSi_DoUnlockByWord(a0, 0x27fffe8, OSi_FreeCartridgeBus, 1);
}
