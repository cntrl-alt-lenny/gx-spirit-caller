struct OSLockWord;
extern int OSi_DoTryLockByWord(unsigned int lockId, struct OSLockWord *lock,
                               void (*callback)(void), int disableFiq);
extern void OSi_AllocateCartridgeBus(void);

int OS_TryLockCartridge(int lockId) {
    return OSi_DoTryLockByWord(lockId, (struct OSLockWord *)0x27fffe8, OSi_AllocateCartridgeBus,
                               1);
}
