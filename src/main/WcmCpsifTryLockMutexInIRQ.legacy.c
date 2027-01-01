/* Takes the mutex from an interrupt, with the interrupt handler as its owner; it can be taken several
 * times. 1 on success, 0 if a thread has it. */
#include "game/wireless_mutex.h"
#include <nitro/os_thread.h>
extern void OS_IrqHandler(void);

int WcmCpsifTryLockMutexInIRQ(OSMutex *o) {
    if (o->thread == 0) {
        o->thread = (OSThread *)OS_IrqHandler;
        o->count++;
        return 1;
    }
    if (o->thread == (OSThread *)OS_IrqHandler) {
        o->count++;
        return 1;
    }
    return 0;
}
