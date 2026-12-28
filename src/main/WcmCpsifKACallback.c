#include <nitro/os_thread.h>

union WmEvent;                      /* game/wireless_library.h */

extern void WcmCpsifUnlockMutexInIRQ(OSMutex *mutex);
extern char gWcmCpsifMutex[];

/* The callback of the empty frame; the event is not read. */
void WcmCpsifKACallback(union WmEvent *event) {
    WcmCpsifUnlockMutexInIRQ((OSMutex *)gWcmCpsifMutex);
}
