#include "../game/runtime_locks.h"
#include "../game/thread_state.h"
extern void exit(int arg);
#include <nitro/os_sync.h>

int Runtime_RaiseSignal(int n) {
    SignalHandler callback;
    if (n < 1 || n > 7) {
        return -1;
    }
    if (OS_TryLockMutex(&gRuntimeSignalMutex) == 0) {
        gRuntimeLockOwners[7] = gOsThreadInfo.current->id;
        gCriticalRegionNestCounts[7] = 1;
    } else if (gRuntimeLockOwners[7] == gOsThreadInfo.current->id) {
        gCriticalRegionNestCounts[7]++;
    } else {
        OS_LockMutex(&gRuntimeSignalMutex);
        gRuntimeLockOwners[7] = gOsThreadInfo.current->id;
        gCriticalRegionNestCounts[7] = 1;
    }
    callback = gSignalHandlers[n - 1];
    if (callback != (SignalHandler)1) {
        gSignalHandlers[n - 1] = 0;
    }
    if (--gCriticalRegionNestCounts[7] == 0) {
        OS_UnlockMutex(&gRuntimeSignalMutex);
    }
    if (callback == (SignalHandler)1 || (callback == 0 && n == 1)) {
        return 0;
    }
    if (callback == 0) {
        exit(0);
    }
    callback(n);
    return 0;
}
