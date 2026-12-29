/* __exit: calls the registered functions, the last one first, and ends the program. */
#include "../game/runtime_exit.h"
#include "../game/runtime_locks.h"
#include "../game/exit_callbacks.h"
#include "../game/cps.h"
#include "../game/standard_file.h"
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

struct StandardFile;
extern void Runtime_ExitProcess(void *status);

void __exit(int status) {
    if (OS_TryLockMutex(&gRuntimeExitMutex) == 0) {
        gRuntimeLockOwners[0] = gOsThreadInfo.current->id;
        gCriticalRegionNestCounts[0] = 1;
    } else if (gRuntimeLockOwners[0] == gOsThreadInfo.current->id) {
        gCriticalRegionNestCounts[0]++;
    } else {
        OS_LockMutex(&gRuntimeExitMutex);
        gRuntimeLockOwners[0] = gOsThreadInfo.current->id;
        gCriticalRegionNestCounts[0] = 1;
    }
    while (gExitState[0].count > 0) {
        gExitFunctions[--gExitState[0].count]();
    }
    if (--gCriticalRegionNestCounts[0] == 0) {
        OS_UnlockMutex(&gRuntimeExitMutex);
    }
    if (gExitState[0].last != 0) {
        gExitState[0].last();
        gExitState[0].last = 0;
    }
    Runtime_ExitProcess((void *)Runtime_FlushStream(0));
}
