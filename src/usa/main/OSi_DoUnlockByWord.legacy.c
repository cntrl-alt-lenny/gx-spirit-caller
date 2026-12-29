#include "../game/irq_control.h"
#include "../game/system_start.h"
#include <nitro/os_irq.h>

#include <nitro/os_lock.h>

int OSi_DoUnlockByWord(int lockId, OSLockWord *lock, void (*callback)(void), int disableFiq) {
    if (lockId != lock->owner) {
        return -2;
    }
    int saved;

    if (disableFiq != 0) {
        saved = OS_DisableInterrupts_IrqAndFiq();
    } else {
        saved = OS_DisableIrq();
    }
    lock->owner = 0;
    if (callback != 0) {
        callback();
    }
    lock->word = 0;
    if (disableFiq != 0) {
        OS_RestoreInterrupts_IrqAndFiq(saved);
    } else {
        OS_RestoreIrq(saved);
    }
    return 0;
}
