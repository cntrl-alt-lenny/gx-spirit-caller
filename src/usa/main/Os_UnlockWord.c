/* Os_UnlockWord: thunk — `OSi_DoUnlockByWord` with r3 = mov #0x0. */

struct OSLockWord;
extern int OSi_DoUnlockByWord(int lockId, struct OSLockWord *lock, void (*callback)(void), int d);

int Os_UnlockWord(int id, struct OSLockWord *lock, void (*callback)(void)) {
    return OSi_DoUnlockByWord(id, lock, callback, 0x0);
}
