/* OSi_DoTryLockByWord: save an IRQ-like state (via OS_DisableInterrupts_IrqAndFiq(a0) if a3, else
 * OS_DisableIrq), atomically swap a0 into *a1, and if the OLD value was 0
 * run a callback (a2, if set) and stamp *a1's halfword field. Finally
 * restore the saved state (OS_RestoreInterrupts_IrqAndFiq if a3, else OS_RestoreIrq) and
 * return the swap result. */

#include <nitro/os_irq.h>

extern int OS_DisableInterrupts_IrqAndFiq(void);
extern void OS_RestoreInterrupts_IrqAndFiq(int state);
extern unsigned int MI_SwapWord(unsigned int setData, volatile unsigned int *destp);

typedef void (*Callback_020909d0)(void);

int OSi_DoTryLockByWord(unsigned int lockId, void *lock, Callback_020909d0 callback, int a3) {
    int saved;
    unsigned int result;

    if (a3 != 0) {
        saved = OS_DisableInterrupts_IrqAndFiq();
    } else {
        saved = OS_DisableIrq();
    }

    result = MI_SwapWord(lockId, (volatile unsigned int *)lock);
    if (result == 0) {
        if (callback != 0) {
            callback();
        }
        *(short *)((char *)lock + 4) = (short)lockId;
    }

    if (a3 != 0) {
        OS_RestoreInterrupts_IrqAndFiq(saved);
    } else {
        OS_RestoreIrq(saved);
    }
    return result;
}
