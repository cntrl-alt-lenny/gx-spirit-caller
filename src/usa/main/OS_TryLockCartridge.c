extern int OSi_DoTryLockByWord(int lockId, int lock, void *callback, int a3);
extern void OSi_AllocateCartridgeBus(void);

int OS_TryLockCartridge(int lockId) {
    return OSi_DoTryLockByWord(lockId, 0x27fffe8, OSi_AllocateCartridgeBus, 1);
}
