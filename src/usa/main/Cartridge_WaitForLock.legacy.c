/* Cartridge_WaitForLock: takes the slot, and returns with interrupts off. */
#include "../game/cartridge_slot.h"
#include <nitro/os_irq.h>

#define SLOT_LOCK_WORD ((struct OSLockWord *)0x027fffe8)

struct OSLockWord;
extern unsigned short OS_ReadOwnerOfLockWord(struct OSLockWord *lock);
extern int OS_TryLockCartridge(int lockId);

void Cartridge_WaitForLock(int lockId, CartridgeLock *lock) {
    for (;;) {
        lock->irq = OS_DisableIrq();
        /* this processor's lock numbers have bit 6 */
        lock->wasLocked = OS_ReadOwnerOfLockWord(SLOT_LOCK_WORD) & 0x40;
        if (lock->wasLocked != 0) {
            return;
        }
        if (OS_TryLockCartridge(lockId) == 0) {
            return;
        }
        OS_RestoreIrq(lock->irq);
        WaitByLoop(1);
    }
}
