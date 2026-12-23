extern int OSi_DoTryLockByWord(int a0, int a1, void *a2, int a3);
extern void OSi_AllocateCartridgeBus(void);

int OS_TryLockCartridge(int a0) {
    return OSi_DoTryLockByWord(a0, 0x27fffe8, OSi_AllocateCartridgeBus, 1);
}
