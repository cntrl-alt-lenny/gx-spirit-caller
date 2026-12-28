#include <nitro/os_irq.h>
#include <nitro/os_lock.h>

extern int OS_DisableInterrupts_IrqAndFiq(void);
extern void OS_RestoreInterrupts_IrqAndFiq(int state);
extern unsigned long MI_SwapWord(unsigned long value, volatile unsigned long *dst);

/* Takes the lock if it is free, and calls callback (NULL for none) while interrupts are off; with
 * disableFiq the fast ones too. Returns 0, or when it is not free the number that was swapped in
 * last, which need not be the holder's. */
int OSi_DoTryLockByWord(unsigned int lockId, OSLockWord *lock, void (*callback)(void),
    int disableFiq) {
    int irq;
    unsigned int previous;

    if (disableFiq != 0) {
        irq = OS_DisableInterrupts_IrqAndFiq();
    } else {
        irq = OS_DisableIrq();
    }

    previous = MI_SwapWord(lockId, (volatile unsigned long *)&lock->word);
    if (previous == 0) {
        if (callback != 0) {
            callback();
        }
        lock->owner = lockId;
    }

    if (disableFiq != 0) {
        OS_RestoreInterrupts_IrqAndFiq(irq);
    } else {
        OS_RestoreIrq(irq);
    }
    return previous;
}
