#include "../game/wireless_mutex.h"
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

extern void OS_IrqHandler(void);

/* Gives back one hold of a mutex that the interrupt handler owns, by the address of OS_IrqHandler. */
void WcmCpsifUnlockMutexInIRQ(OSMutex *mutex) {
    if (mutex->thread != (OSThread *)OS_IrqHandler) {
        return;
    }
    mutex->count = mutex->count - 1;
    if (mutex->count != 0) {
        return;
    }
    mutex->thread = 0;
    OS_WakeupThread(&mutex->waiting);
}
