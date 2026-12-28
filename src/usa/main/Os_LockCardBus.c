#define CARD_BUS_LOCK 0x027fffe0 /* an OSLockWord that both processors use */

extern int Os_LockWord(int a, int b, int c); /* lock number, address of the lock, callback */
extern void OSi_AllocateCardBus(void);

/* Waits for the bus of the game card and takes it for this processor. */
int Os_LockCardBus(int lockId) {
    return Os_LockWord(lockId, CARD_BUS_LOCK, (int)OSi_AllocateCardBus);
}
