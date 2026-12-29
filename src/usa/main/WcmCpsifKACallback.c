#include "../game/wireless_mutex.h"

#include <nitro/os_thread.h>

union WmEvent;                      /* game/wireless_library.h */

/* The callback of the empty frame; the event is not read. */
void WcmCpsifKACallback(union WmEvent *event) {
    WcmCpsifUnlockMutexInIRQ(&gWcmCpsifMutex.mutex);
}
