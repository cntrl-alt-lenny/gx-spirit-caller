/* WcmCpsifTryLockMutexInIRQ: take a reference on o for OS_IrqHandler: claim an unowned
 * slot (f8) for it, or add a reference when it already owns it; 1 on
 * success, 0 when another owner holds the slot. */
#include "../game/wireless_mutex.h"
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
