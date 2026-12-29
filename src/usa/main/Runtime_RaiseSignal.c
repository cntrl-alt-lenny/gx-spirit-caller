#include "../game/runtime_state.h"
#include <nitro/os_sync.h>

typedef struct Obj { char pad[8]; int f8; int fc; } Obj;
typedef struct Thread { char pad[0x6c]; int id; } Thread;
typedef struct { int pad; Thread *current; } ThreadState;
typedef struct { char pad[0x1c]; int value; } State;
typedef void (*Callback)(int);
extern Obj gRuntimeSignalMutex;
extern ThreadState gOsThreadInfo;
extern State gRuntimeLockOwners;
extern State gCriticalRegionNestCounts;
extern Callback gSignalHandlers[];
int Runtime_RaiseSignal(int n) {
    Callback callback;
    if (n < 1 || n > 7) return -1;
    if (OS_TryLockMutex(&gRuntimeSignalMutex) == 0) {
        gRuntimeLockOwners.value = gOsThreadInfo.current->id;
        gCriticalRegionNestCounts.value = 1;
    } else if (gRuntimeLockOwners.value == gOsThreadInfo.current->id) {
        gCriticalRegionNestCounts.value++;
    } else {
        OS_LockMutex((char *)&gRuntimeSignalMutex);
        gRuntimeLockOwners.value = gOsThreadInfo.current->id;
        gCriticalRegionNestCounts.value = 1;
    }
    callback = gSignalHandlers[n - 1];
    if (callback != (Callback)1) gSignalHandlers[n - 1] = 0;
    if (--gCriticalRegionNestCounts.value == 0) OS_UnlockMutex(&gRuntimeSignalMutex);
    if (callback == (Callback)1 || (callback == 0 && n == 1)) return 0;
    if (callback == 0) exit(0);
    callback(n);
    return 0;
}
