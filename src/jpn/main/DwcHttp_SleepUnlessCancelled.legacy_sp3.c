#include <nitro/os_sync.h>
#include "../game/dwc_http.h"

extern void OS_GetLowEntropyData(unsigned int *out);
extern void CPS_SslAddRandomSeed(void *data, int size);
extern void OS_Sleep(unsigned int delay);

/* A step's pause in the request thread: feeds the SSL random seed of an https request, returns 0
 * when the thread has been asked to stop, else sleeps 10 ms and returns 1. */
int DwcHttp_SleepUnlessCancelled(DwcHttp *http) {
    if (http->secure == 1) {
        OS_GetLowEntropyData(http->randomSeed);
        CPS_SslAddRandomSeed(http->randomSeed, sizeof(http->randomSeed));
    }
    OS_LockMutex(&http->stopMutex);
    if (http->stop == 1) {
        OS_UnlockMutex(&http->stopMutex);
        return 0;
    }
    OS_UnlockMutex(&http->stopMutex);
    OS_Sleep(10);
    return 1;
}
